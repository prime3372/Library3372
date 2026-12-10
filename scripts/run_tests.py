#!/usr/bin/env python3
"""Compile and run unit tests under tests/."""

import argparse
from collections.abc import Iterator
from concurrent.futures import ThreadPoolExecutor, as_completed
from contextlib import contextmanager
import json
import os
from pathlib import Path
import subprocess
import sys
import tempfile
import threading

try:
    import fcntl
except ImportError:
    fcntl = None

try:
    import resource
except ImportError:
    resource = None

REPO_ROOT = Path(__file__).resolve().parent.parent
TESTS_DIR = REPO_ROOT / "tests"
TIMEOUTS_CONFIG_FILE = TESTS_DIR / "timeouts.json"
MAX_WORKERS = 16


def get_lock_paths() -> tuple[Path, Path]:
    """Return shared machine-wide lock file paths for gate and runner locks."""
    tmp_dir = Path("/tmp")
    lock_dir = tmp_dir if tmp_dir.is_dir() and os.access(tmp_dir, os.W_OK) else Path(tempfile.gettempdir())
    uid_suffix = f"_{os.getuid()}" if hasattr(os, "getuid") else ""
    return (
        lock_dir / f"library3372_runner_gate{uid_suffix}.lock",
        lock_dir / f"library3372_runner{uid_suffix}.lock",
    )
DEFAULT_TIMEOUT_SEC = 2.0
DEFAULT_SANITIZE_TIMEOUT_SEC = 5.0

BASE_COMPILE_CMD = [
    "g++",
    "-std=c++20",
    "-march=native",
    "-Wall",
    "-Wextra",
    "-Wconversion",
    "-Wshadow",
    "-Werror",
    "-I",
    str(REPO_ROOT),
]

NORMAL_FLAGS = ["-O2"]
SANITIZE_FLAGS = [
    "-O1",
    "-g",
    "-fsanitize=address,undefined",
    "-fno-sanitize-recover=all",
    "-fno-omit-frame-pointer",
]

abort_event = threading.Event()
print_lock = threading.Lock()


def write_error_log(
    file_path: Path, stage: str, message: str, stdout: str, stderr: str
) -> None:
    with print_lock:
        print(f"File: {file_path}")
        print(f"Stage: {stage}")
        print(f"Error: {message}")
        print("-" * 40)
        print(f"[STDOUT]\n{stdout}")
        print("-" * 40)
        print(f"[STDERR]\n{stderr}")
        print("-" * 40 + "\n")


def unlimit_stack() -> None:
    """Raise stack size limit to the hard limit for deep recursion in tests."""
    if resource is None:
        return
    soft, hard = resource.getrlimit(resource.RLIMIT_STACK)
    if soft != hard:
        resource.setrlimit(resource.RLIMIT_STACK, (hard, hard))


def discover_test_files(targets: list[str]) -> list[Path]:
    """Collect .cpp test files from targets or TESTS_DIR."""
    if not targets:
        if not TESTS_DIR.is_dir():
            raise FileNotFoundError(f"Directory '{TESTS_DIR}' not found.")
        return sorted(TESTS_DIR.rglob("*.cpp"))

    found: list[Path] = []
    for raw_target in targets:
        path = Path(raw_target)
        if not path.is_absolute():
            path = (Path.cwd() / path).resolve()
        if not path.exists():
            raise FileNotFoundError(f"Target '{raw_target}' not found.")
        if path.is_dir():
            found.extend(sorted(path.rglob("*.cpp")))
        elif path.is_file():
            if path.suffix != ".cpp":
                raise ValueError(f"Target '{raw_target}' is not a .cpp file.")
            found.append(path)
        else:
            raise ValueError(f"Target '{raw_target}' is neither a file nor a directory.")

    return sorted(dict.fromkeys(found))


def compile_test(
    idx: int,
    cpp_file: Path,
    bin_dir: Path,
    sanitize: bool,
    debug: bool,
) -> Path | None:
    if abort_event.is_set():
        return None

    ext = ".exe" if os.name == "nt" else ".out"
    out_exe = bin_dir / f"test_{idx}_{cpp_file.stem}{ext}"
    flags = list(SANITIZE_FLAGS if sanitize else NORMAL_FLAGS)
    if debug:
        flags.append("-DLIBRARY3372_DEBUG")
    if os.name == "nt":
        flags.append("-Wl,--stack,268435456")
    compile_args = BASE_COMPILE_CMD + flags + [str(cpp_file), "-o", str(out_exe)]

    try:
        comp_res = subprocess.run(compile_args, capture_output=True, text=True)
        if comp_res.returncode != 0:
            abort_event.set()
            write_error_log(
                cpp_file,
                "Compilation",
                f"Exit code {comp_res.returncode}",
                comp_res.stdout,
                comp_res.stderr,
            )
            return None
    except Exception as exc:
        abort_event.set()
        write_error_log(cpp_file, "Compilation", str(exc), "", "")
        return None

    return out_exe


def run_test(cpp_file: Path, out_exe: Path, timeout_sec: float) -> bool:
    if abort_event.is_set():
        return False

    try:
        run_res = subprocess.run(
            [str(out_exe)],
            capture_output=True,
            text=True,
            timeout=timeout_sec,
            preexec_fn=unlimit_stack if resource is not None else None,
        )
        if run_res.returncode != 0:
            abort_event.set()
            write_error_log(
                cpp_file,
                "Execution",
                f"Runtime Error (Exit code {run_res.returncode})",
                run_res.stdout,
                run_res.stderr,
            )
            return False
    except subprocess.TimeoutExpired as exc:
        abort_event.set()
        stdout = exc.stdout.decode(errors="replace") if exc.stdout else ""
        stderr = exc.stderr.decode(errors="replace") if exc.stderr else ""
        write_error_log(
            cpp_file,
            "Execution",
            f"Timeout ({timeout_sec:g}s exceeded)",
            stdout,
            stderr,
        )
        return False
    except Exception as exc:
        abort_event.set()
        write_error_log(cpp_file, "Execution", str(exc), "", "")
        return False

    return True


def load_timeout_overrides() -> dict[Path, dict[str, float]]:
    """Load per-file timeout overrides from tests/timeouts.json."""
    if not TIMEOUTS_CONFIG_FILE.is_file():
        return {}

    raw = json.loads(TIMEOUTS_CONFIG_FILE.read_text(encoding="utf-8"))
    if not isinstance(raw, dict):
        raise ValueError(f"{TIMEOUTS_CONFIG_FILE}: top-level value must be a JSON object.")

    overrides: dict[Path, dict[str, float]] = {}
    for rel_path, entry in raw.items():
        if not isinstance(rel_path, str):
            raise ValueError(f"{TIMEOUTS_CONFIG_FILE}: keys must be strings.")
        target = (TESTS_DIR / rel_path).resolve()
        try:
            target.relative_to(TESTS_DIR.resolve())
        except ValueError as exc:
            raise ValueError(
                f"{TIMEOUTS_CONFIG_FILE}: '{rel_path}' must be inside tests/."
            ) from exc
        if not target.is_file() or target.suffix != ".cpp":
            raise ValueError(
                f"{TIMEOUTS_CONFIG_FILE}: '{rel_path}' does not point to an existing .cpp test file."
            )
        if not isinstance(entry, dict):
            raise ValueError(
                f"{TIMEOUTS_CONFIG_FILE}: value for '{rel_path}' must be an object."
            )
        parsed: dict[str, float] = {}
        for mode_key, sec in entry.items():
            if mode_key not in ("standard", "sanitize"):
                raise ValueError(
                    f"{TIMEOUTS_CONFIG_FILE}: unknown key '{mode_key}' for '{rel_path}' "
                    "(expected 'standard' or 'sanitize')."
                )
            if isinstance(sec, bool) or not isinstance(sec, (int, float)) or sec <= 0:
                raise ValueError(
                    f"{TIMEOUTS_CONFIG_FILE}: '{mode_key}' for '{rel_path}' must be a positive number."
                )
            parsed[mode_key] = float(sec)
        overrides[target] = parsed
    return overrides


def parse_shard(raw: str) -> tuple[int, int]:
    """Parse a 1-based shard specification of the form 'K/N'."""
    parts = raw.split("/")
    if len(parts) != 2:
        raise ValueError(f"Invalid --shard '{raw}': expected 'K/N' (e.g., '1/4').")
    try:
        index = int(parts[0])
        total = int(parts[1])
    except ValueError as exc:
        raise ValueError(f"Invalid --shard '{raw}': expected integers 'K/N'.") from exc
    if total < 1 or not (1 <= index <= total):
        raise ValueError(
            f"Invalid --shard '{raw}': require 1 <= K <= N and N >= 1."
        )
    return index, total


@contextmanager
def acquire_test_lock() -> Iterator[None]:
    """Acquire a shared lock so tests can run concurrently with each other but not with benchmarks."""
    if fcntl is None:
        print(
            "Warning: fcntl is unavailable; proceeding without cross-process lock.",
            file=sys.stderr,
            flush=True,
        )
        yield
        return

    gate_path, runner_path = get_lock_paths()
    with runner_path.open("a+") as runner_fp:
        with gate_path.open("a+") as gate_fp:
            try:
                fcntl.flock(gate_fp.fileno(), fcntl.LOCK_SH | fcntl.LOCK_NB)
            except BlockingIOError:
                print(
                    "Waiting for running benchmark to finish...",
                    file=sys.stderr,
                    flush=True,
                )
                fcntl.flock(gate_fp.fileno(), fcntl.LOCK_SH)
            try:
                fcntl.flock(runner_fp.fileno(), fcntl.LOCK_SH)
            finally:
                fcntl.flock(gate_fp.fileno(), fcntl.LOCK_UN)
        try:
            yield
        finally:
            fcntl.flock(runner_fp.fileno(), fcntl.LOCK_UN)


def main() -> int:
    parser = argparse.ArgumentParser(description="Compile and run C++ unit tests.")
    parser.add_argument(
        "targets",
        nargs="*",
        help="Test .cpp files or directories (default: tests/).",
    )
    parser.add_argument(
        "--sanitize",
        action="store_true",
        help="Enable AddressSanitizer, LeakSanitizer, and UndefinedBehaviorSanitizer.",
    )
    parser.add_argument(
        "--debug",
        action="store_true",
        help="Define LIBRARY3372_DEBUG to enable extended debug assertions.",
    )
    parser.add_argument(
        "--timeout",
        type=float,
        default=None,
        help=(
            f"Timeout per test in seconds (default: {DEFAULT_TIMEOUT_SEC:g}, "
            f"or {DEFAULT_SANITIZE_TIMEOUT_SEC:g} with --sanitize)."
        ),
    )
    parser.add_argument(
        "--shard",
        type=str,
        default=None,
        help="Run only the K-th of N shards using round-robin distribution (format: K/N, 1-indexed).",
    )
    args = parser.parse_args()

    if args.timeout is not None and args.timeout <= 0:
        print("Error: --timeout must be > 0.", file=sys.stderr)
        return 1

    default_timeout_sec = (
        DEFAULT_SANITIZE_TIMEOUT_SEC if args.sanitize else DEFAULT_TIMEOUT_SEC
    )
    timeout_mode_key = "sanitize" if args.sanitize else "standard"
    try:
        timeout_overrides = load_timeout_overrides()
    except (OSError, ValueError, json.JSONDecodeError) as exc:
        print(f"Error: {exc}", file=sys.stderr)
        return 1

    shard: tuple[int, int] | None = None
    if args.shard is not None:
        try:
            shard = parse_shard(args.shard)
        except ValueError as exc:
            print(f"Error: {exc}", file=sys.stderr)
            return 1

    try:
        cpp_files = discover_test_files(args.targets)
    except (FileNotFoundError, ValueError) as exc:
        print(f"Error: {exc}", file=sys.stderr)
        return 1

    if not cpp_files:
        print("No .cpp files found.")
        return 0

    total_files = len(cpp_files)
    if shard is not None:
        shard_index, shard_total = shard
        cpp_files = cpp_files[shard_index - 1 :: shard_total]
        if not cpp_files:
            print(
                f"Found {total_files} .cpp files; shard {shard_index}/{shard_total} has no files to run."
            )
            return 0

    if args.sanitize and args.debug:
        mode = "with sanitizers + LIBRARY3372_DEBUG"
    elif args.sanitize:
        mode = "with sanitizers"
    elif args.debug:
        mode = "with LIBRARY3372_DEBUG"
    else:
        mode = "standard mode"
    if shard is not None:
        shard_index, shard_total = shard
        print(
            f"Found {total_files} .cpp files. Running shard {shard_index}/{shard_total} "
            f"({len(cpp_files)} files, {mode})..."
        )
    else:
        print(f"Found {len(cpp_files)} .cpp files. Starting execution ({mode})...")

    compile_workers = min(MAX_WORKERS, os.cpu_count() or 4)
    success_count = 0
    with acquire_test_lock():
        with tempfile.TemporaryDirectory() as tmp_dir:
            bin_dir = Path(tmp_dir)
            compiled: list[tuple[Path, Path]] = []
            with ThreadPoolExecutor(max_workers=compile_workers) as executor:
                futures = {
                    executor.submit(
                        compile_test,
                        idx,
                        f,
                        bin_dir,
                        args.sanitize,
                        args.debug,
                    ): f
                    for idx, f in enumerate(cpp_files)
                }

                for future in as_completed(futures):
                    if abort_event.is_set():
                        break

                    out_exe = future.result()
                    if out_exe is not None:
                        compiled.append((futures[future], out_exe))

            if not abort_event.is_set():
                compiled.sort(key=lambda item: item[0])
                for cpp_file, out_exe in compiled:
                    if args.timeout is not None:
                        file_timeout = args.timeout
                    else:
                        file_timeout = timeout_overrides.get(
                            cpp_file.resolve(), {}
                        ).get(timeout_mode_key, default_timeout_sec)
                    if not run_test(cpp_file, out_exe, file_timeout):
                        break
                    success_count += 1

    if abort_event.is_set():
        print("\n[FATAL] Error occurred. Execution aborted.")
        return 1

    print(f"\n[SUCCESS] All {success_count} files compiled and executed successfully.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
