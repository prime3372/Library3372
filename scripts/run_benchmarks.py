#!/usr/bin/env python3
"""Run performance benchmarks for tasks under benchmarks/<category>/<task>/."""

import argparse
from contextlib import contextmanager
import fnmatch
import json
import math
import os
import random
import resource
import statistics
import subprocess
import sys
import tempfile
from collections.abc import Callable, Iterator
from concurrent.futures import ThreadPoolExecutor, as_completed
from dataclasses import dataclass, field
from decimal import Decimal
from pathlib import Path
from typing import Any

try:
    import fcntl
except ImportError:
    fcntl = None

REPO_ROOT = Path(__file__).resolve().parent.parent
BENCHMARKS_DIR = REPO_ROOT / "benchmarks"
DEFAULT_TIMEOUT_SEC = 10.0


def get_lock_paths() -> tuple[Path, Path]:
    """Return shared machine-wide lock file paths for gate and runner locks."""
    tmp_dir = Path("/tmp")
    lock_dir = tmp_dir if tmp_dir.is_dir() and os.access(tmp_dir, os.W_OK) else Path(tempfile.gettempdir())
    uid_suffix = f"_{os.getuid()}" if hasattr(os, "getuid") else ""
    return (
        lock_dir / f"library3372_runner_gate{uid_suffix}.lock",
        lock_dir / f"library3372_runner{uid_suffix}.lock",
    )

# Omit -Werror/-Wconversion/-Wshadow so third-party baseline solutions compile cleanly.
COMPILE_CMD = [
    "g++",
    "-std=c++20",
    "-march=native",
    "-O2",
    "-Wall",
    "-Wextra",
    "-I",
    str(REPO_ROOT),
]


@dataclass(frozen=True)
class CaseSpec:
    name: str
    generator: Path
    generator_rel: str
    args: tuple[str, ...]
    runs: int
    warmups: int
    timeout_sec: float


@dataclass(frozen=True)
class RunOutput:
    skipped: bool
    skip_reason: str
    answer_hash: str | None
    timings_sec: dict[str, float]


@dataclass(frozen=True)
class CaseSolResult:
    status: str  # "OK", "SKIP", or an error status
    detail: str
    answer_hash: str | None
    medians_sec: dict[str, float]


@dataclass
class SolutionRunState:
    expected_hash: str | None = None
    expected_sections: list[str] | None = None
    section_samples: dict[str, list[float]] = field(default_factory=dict)
    total_samples: list[float] = field(default_factory=list)
    terminal_result: CaseSolResult | None = None


@dataclass(frozen=True)
class FilterSpec:
    case_includes: tuple[str, ...]
    case_excludes: tuple[str, ...]
    sol_includes: tuple[str, ...]
    sol_excludes: tuple[str, ...]

    @property
    def active(self) -> bool:
        return bool(
            self.case_includes
            or self.case_excludes
            or self.sol_includes
            or self.sol_excludes
        )


def matches_patterns(
    candidates: tuple[str, ...],
    includes: tuple[str, ...],
    excludes: tuple[str, ...],
) -> bool:
    """Return whether candidates pass case-sensitive glob include and exclude filters."""
    if includes and not any(fnmatch.fnmatchcase(c, pat) for c in candidates for pat in includes):
        return False
    if excludes and any(fnmatch.fnmatchcase(c, pat) for c in candidates for pat in excludes):
        return False
    return True


def parse_solution_output(stdout: str) -> RunOutput:
    """Parse structured benchmark output from a solution's stdout."""
    skipped = False
    skip_reason = ""
    answer_hash: str | None = None
    timings_sec: dict[str, float] = {}

    for raw_line in stdout.splitlines():
        line = raw_line.strip()
        if not line:
            continue

        parts = line.split()
        cmd = parts[0]

        if cmd == "skip":
            if skipped or answer_hash is not None or timings_sec:
                raise ValueError("Invalid output: 'skip' cannot be combined with other directives")
            skipped = True
            skip_reason = line[len("skip"):].strip()
        elif cmd == "hash":
            if skipped:
                raise ValueError("Invalid output: 'hash' cannot appear after 'skip'")
            if len(parts) != 2:
                raise ValueError(f"Invalid 'hash' line: {line!r}")
            if answer_hash is not None:
                raise ValueError("Duplicate 'hash' line")
            hash_str = parts[1]
            if not hash_str.isascii() or not hash_str.isdigit():
                raise ValueError(f"Invalid 'hash' value (expected 64-bit unsigned integer): {hash_str!r}")
            hash_int = int(hash_str)
            if hash_int >= (1 << 64) or hash_str != str(hash_int):
                raise ValueError(f"Invalid 'hash' value (expected canonical 64-bit unsigned integer): {hash_str!r}")
            answer_hash = hash_str
        elif cmd == "time":
            if skipped:
                raise ValueError("Invalid output: 'time' cannot appear after 'skip'")
            if len(parts) != 3:
                raise ValueError(f"Invalid 'time' line: {line!r}")
            section, value_str = parts[1], parts[2]
            if section in timings_sec:
                raise ValueError(f"Duplicate timing section: {section!r}")
            try:
                value = float(value_str)
            except ValueError as exc:
                raise ValueError(f"Invalid timing value {value_str!r} for section {section!r}") from exc
            if not math.isfinite(value) or value < 0.0:
                raise ValueError(f"Timing value must be finite and non-negative, got {value}")
            timings_sec[section] = value
        else:
            raise ValueError(f"Unexpected output line: {line!r}")

    if skipped:
        return RunOutput(skipped=True, skip_reason=skip_reason, answer_hash=None, timings_sec={})

    if answer_hash is None:
        raise ValueError("Missing required 'hash' line")
    if not timings_sec:
        raise ValueError("Missing required 'time' line")

    return RunOutput(skipped=False, skip_reason="", answer_hash=answer_hash, timings_sec=timings_sec)


def compile_cpp(source: Path, output: Path) -> str:
    """Compile a C++ source file, returning warnings on success or raising RuntimeError on failure."""
    cmd = COMPILE_CMD + [str(source), "-o", str(output)]
    res = subprocess.run(cmd, capture_output=True, text=True)
    if res.returncode != 0:
        details = res.stderr.strip() or res.stdout.strip()
        raise RuntimeError(f"Compilation failed for {source}:\n{details}")
    return res.stderr.strip()


def load_task_config(
    task_dir: Path,
    runs_override: int | None,
    warmups_override: int | None,
    timeout_override: float | None,
) -> list[CaseSpec]:
    """Load and validate task.json in task_dir."""
    config_path = task_dir / "task.json"
    with config_path.open("r", encoding="utf-8") as f:
        raw = json.load(f)

    if not isinstance(raw, dict):
        raise ValueError(f"{config_path}: root must be a JSON object")

    raw_cases = raw.get("cases")
    if not isinstance(raw_cases, list) or not raw_cases:
        raise ValueError(f"{config_path}: 'cases' must be a non-empty list")

    generators_dir = (task_dir / "generators").resolve()
    if not generators_dir.is_dir():
        raise ValueError(f"{task_dir}: missing 'generators' directory")

    cases: list[CaseSpec] = []
    seen_names: set[str] = set()
    for idx, entry in enumerate(raw_cases):
        if not isinstance(entry, dict):
            raise ValueError(f"{config_path}: case #{idx} must be an object")

        gen_rel = entry.get("generator")
        if not isinstance(gen_rel, str) or not gen_rel:
            raise ValueError(f"{config_path}: case #{idx} missing 'generator'")

        gen_path = (generators_dir / gen_rel).resolve()
        try:
            gen_path.relative_to(generators_dir)
        except ValueError as exc:
            raise ValueError(f"{config_path}: generator path escapes generators/: {gen_rel}") from exc
        if not gen_path.is_file():
            raise ValueError(f"{config_path}: generator not found: {gen_path}")
        if gen_path.suffix != ".cpp":
            raise ValueError(f"{config_path}: generator must be a .cpp file: {gen_path.name}")

        raw_args = entry.get("args", [])
        if not isinstance(raw_args, list):
            raise ValueError(f"{config_path}: case #{idx} 'args' must be a list")
        args_tuple = tuple(str(a) for a in raw_args)

        name = entry.get("name")
        if not isinstance(name, str) or not name.strip():
            raise ValueError(f"{config_path}: case #{idx} 'name' must be a non-empty string")
        if name in seen_names:
            raise ValueError(f"{config_path}: duplicate case name: {name!r}")
        seen_names.add(name)

        raw_case_runs = entry.get("runs")
        if not isinstance(raw_case_runs, int) or isinstance(raw_case_runs, bool) or raw_case_runs < 1:
            raise ValueError(f"{config_path}: case {name!r} must specify 'runs' as an integer >= 1")
        case_runs = runs_override if runs_override is not None else raw_case_runs

        raw_case_warmups = entry.get("warmups")
        if not isinstance(raw_case_warmups, int) or isinstance(raw_case_warmups, bool) or raw_case_warmups < 0:
            raise ValueError(f"{config_path}: case {name!r} must specify 'warmups' as an integer >= 0")
        case_warmups = warmups_override if warmups_override is not None else raw_case_warmups

        raw_case_timeout = entry.get("timeout_sec", DEFAULT_TIMEOUT_SEC)
        if (
            not isinstance(raw_case_timeout, (int, float))
            or isinstance(raw_case_timeout, bool)
            or not math.isfinite(raw_case_timeout)
            or raw_case_timeout <= 0
        ):
            raise ValueError(f"{config_path}: case {name!r} must specify 'timeout_sec' as a positive number")
        case_timeout = float(timeout_override if timeout_override is not None else raw_case_timeout)

        cases.append(
            CaseSpec(
                name=name,
                generator=gen_path,
                generator_rel=gen_rel,
                args=args_tuple,
                runs=case_runs,
                warmups=case_warmups,
                timeout_sec=case_timeout,
            )
        )

    return cases


def unlimit_stack() -> None:
    """Raise stack size limit to the hard limit for deep recursion in solutions."""
    soft, hard = resource.getrlimit(resource.RLIMIT_STACK)
    if soft != hard:
        resource.setrlimit(resource.RLIMIT_STACK, (hard, hard))


def select_pinned_cpu() -> int | None:
    """Select one CPU core randomly from highest-capacity non-zero cores."""
    if not hasattr(os, "sched_getaffinity") or not hasattr(os, "sched_setaffinity"):
        return None
    try:
        allowed = sorted(os.sched_getaffinity(0))
    except OSError:
        return None
    if not allowed:
        return None

    def read_sysfs_int(cpu: int, rel: str) -> int | None:
        path = Path(f"/sys/devices/system/cpu/cpu{cpu}/{rel}")
        try:
            return int(path.read_text(encoding="utf-8").strip())
        except (OSError, ValueError):
            return None

    candidates = allowed
    for metric in ("cpu_capacity", "cpufreq/cpuinfo_max_freq"):
        scored = [(c, read_sysfs_int(c, metric)) for c in candidates]
        vals = [val for _, val in scored if val is not None]
        if len(vals) == len(candidates) and vals:
            best = max(vals)
            candidates = [c for c, val in scored if val == best]
            break

    non_zero = [c for c in candidates if c != 0]
    pool = non_zero if non_zero else candidates
    return random.choice(pool)


def make_solution_preexec(pinned_cpu: int | None) -> Callable[[], None]:
    """Create preexec_fn that raises stack limit and pins CPU affinity if available."""
    def preexec() -> None:
        unlimit_stack()
        if pinned_cpu is not None and hasattr(os, "sched_setaffinity"):
            try:
                os.sched_setaffinity(0, {pinned_cpu})
            except OSError:
                pass
    return preexec


def generate_cases(
    cases: list[CaseSpec],
    bin_dir: Path,
    cases_dir: Path,
    temp_cwd: Path,
) -> dict[str, Path]:
    """Compile generators once and generate all test case files into cases_dir."""
    compiled_gens: dict[Path, Path] = {}
    for case in cases:
        if case.generator in compiled_gens:
            continue
        exe_path = bin_dir / f"gen_{len(compiled_gens)}_{case.generator.stem}.out"
        compile_cpp(case.generator, exe_path)
        compiled_gens[case.generator] = exe_path

    case_files: dict[str, Path] = {}
    for idx, case in enumerate(cases):
        out_path = cases_dir / f"case_{idx:03d}.in"
        cmd = [str(compiled_gens[case.generator])] + list(case.args)
        try:
            with out_path.open("wb") as out_f:
                res = subprocess.run(
                    cmd,
                    stdout=out_f,
                    stderr=subprocess.PIPE,
                    cwd=temp_cwd,
                    timeout=case.timeout_sec,
                    preexec_fn=unlimit_stack,
                )
        except subprocess.TimeoutExpired as exc:
            raise RuntimeError(f"Generator timed out for case {case.name!r} after {case.timeout_sec}s") from exc

        if res.returncode != 0:
            err = res.stderr.decode("utf-8", errors="replace").strip()
            raise RuntimeError(
                f"Generator failed for case {case.name!r} (exit code {res.returncode}):\n{err}"
            )
        case_files[case.name] = out_path

    return case_files


def execute_one_run(
    exe_path: Path,
    input_path: Path,
    timeout_sec: float,
    phase_label: str,
    preexec_fn: Callable[[], None],
) -> tuple[RunOutput | None, CaseSolResult | None]:
    """Execute one run of a compiled solution and return parsed output or a terminal result."""
    try:
        with input_path.open("rb") as in_f:
            res = subprocess.run(
                [str(exe_path)],
                stdin=in_f,
                capture_output=True,
                text=True,
                timeout=timeout_sec,
                preexec_fn=preexec_fn,
            )
    except subprocess.TimeoutExpired:
        return None, CaseSolResult("TLE", f">{timeout_sec:g}s on {phase_label}", None, {})

    if res.returncode != 0:
        err = res.stderr.strip()
        detail = f"exit {res.returncode}" + (f": {err.splitlines()[0]}" if err else "")
        return None, CaseSolResult("RE", detail, None, {})

    try:
        parsed = parse_solution_output(res.stdout)
    except ValueError as exc:
        return None, CaseSolResult("INVALID", str(exc), None, {})

    if parsed.skipped:
        return None, CaseSolResult("SKIP", parsed.skip_reason, None, {})

    return parsed, None


def run_case(
    sol_names: list[str],
    sol_bins: dict[str, Path],
    input_path: Path,
    runs: int,
    warmups: int,
    timeout_sec: float,
    preexec_fn: Callable[[], None],
) -> dict[str, CaseSolResult]:
    """Run all solutions on one test case with warmups and interleaved rotation."""
    states = {sol_name: SolutionRunState() for sol_name in sol_names}
    total_iters = warmups + runs

    for iter_idx in range(total_iters):
        is_warmup = iter_idx < warmups
        phase_label = (
            f"warmup {iter_idx + 1}" if is_warmup else f"run {iter_idx - warmups + 1}"
        )
        active = [sol for sol in sol_names if states[sol].terminal_result is None]
        if not active:
            break
        shift = iter_idx % len(active)
        order = active[shift:] + active[:shift]

        for sol_name in order:
            st = states[sol_name]
            parsed, err_res = execute_one_run(
                sol_bins[sol_name],
                input_path,
                timeout_sec,
                phase_label,
                preexec_fn,
            )
            if err_res is not None:
                st.terminal_result = err_res
                continue
            assert parsed is not None

            if st.expected_hash is None:
                st.expected_hash = parsed.answer_hash
            elif parsed.answer_hash != st.expected_hash:
                st.terminal_result = CaseSolResult(
                    "HASH_ERROR",
                    f"nondeterministic hash: {st.expected_hash} vs {parsed.answer_hash}",
                    None,
                    {},
                )
                continue

            sections = list(parsed.timings_sec.keys())
            if st.expected_sections is None:
                st.expected_sections = sections
                st.section_samples = {sec: [] for sec in sections}
            elif sections != st.expected_sections:
                st.terminal_result = CaseSolResult(
                    "INVALID",
                    f"inconsistent timing sections across runs: {st.expected_sections} vs {sections}",
                    None,
                    {},
                )
                continue

            if not is_warmup:
                for sec, val in parsed.timings_sec.items():
                    st.section_samples[sec].append(val)
                st.total_samples.append(sum(parsed.timings_sec.values()))

    results: dict[str, CaseSolResult] = {}
    for sol_name in sol_names:
        st = states[sol_name]
        if st.terminal_result is not None:
            results[sol_name] = st.terminal_result
        else:
            medians = {
                sec: statistics.median(vals) for sec, vals in st.section_samples.items()
            }
            if "total" not in medians:
                medians["total"] = statistics.median(st.total_samples)
            results[sol_name] = CaseSolResult("OK", "", st.expected_hash, medians)
    return results


def build_case_report(
    case: CaseSpec,
    sol_names: list[str],
    results: dict[str, CaseSolResult],
) -> tuple[dict[str, Any], bool]:
    """Build one test case's JSON report and verify answer hash consistency."""
    observed_hashes = {
        sol: res.answer_hash
        for sol, res in results.items()
        if res.status == "OK" and res.answer_hash is not None
    }
    unique_hashes = set(observed_hashes.values())
    hash_ok = len(unique_hashes) <= 1
    case_hash = next(iter(unique_hashes)) if observed_hashes and hash_ok else None

    solutions_report: dict[str, dict[str, Any]] = {}
    for sol in sol_names:
        res = results[sol]
        if res.status == "OK":
            if not hash_ok:
                solutions_report[sol] = {
                    "status": "HASH_ERROR",
                    "error": f"hash mismatch across solutions (got {res.answer_hash})",
                }
            else:
                solutions_report[sol] = {
                    "status": "OK",
                    "hash": res.answer_hash,
                    "medians_sec": {sec: round(val, 9) for sec, val in res.medians_sec.items()},
                }
        elif res.status == "SKIP":
            entry: dict[str, Any] = {"status": "SKIP"}
            if res.detail:
                entry["reason"] = res.detail
            solutions_report[sol] = entry
        else:
            solutions_report[sol] = {
                "status": res.status,
                "error": res.detail,
            }

    all_runs_ok = all(res.status in {"OK", "SKIP"} for res in results.values())
    report: dict[str, Any] = {
        "name": case.name,
        "runs": case.runs,
        "warmups": case.warmups,
        "timeout_sec": case.timeout_sec,
        "generator": case.generator_rel,
        "args": list(case.args),
        "hash": case_hash,
        "solutions": solutions_report,
    }
    return report, (hash_ok and all_runs_ok)


def discover_tasks(targets: list[str]) -> list[Path]:
    """Resolve target paths into sorted unique task directories containing task.json."""
    search_roots = [Path(t) for t in targets] if targets else [BENCHMARKS_DIR]
    tasks: list[Path] = []
    seen: set[Path] = set()

    for root in search_roots:
        if not root.exists():
            raise FileNotFoundError(f"Target path not found: {root}")
        if not root.is_dir():
            raise ValueError(f"Expected a directory, got: {root}")
        resolved = root.resolve()
        if (resolved / "task.json").is_file():
            if resolved not in seen:
                seen.add(resolved)
                tasks.append(resolved)
        else:
            for cfg in sorted(resolved.rglob("task.json")):
                task_dir = cfg.parent
                if task_dir not in seen:
                    seen.add(task_dir)
                    tasks.append(task_dir)

    return sorted(tasks)


def format_task_path(task_dir: Path) -> str:
    try:
        return task_dir.relative_to(REPO_ROOT).as_posix()
    except ValueError:
        return str(task_dir)


def prepare_task(
    task_dir: Path,
    runs_override: int | None,
    warmups_override: int | None,
    timeout_override: float | None,
    filters: FilterSpec,
) -> tuple[str, list[CaseSpec], list[tuple[str, Path]]]:
    """Load task config, discover solutions, and apply case/solution filters."""
    rel_task = format_task_path(task_dir)

    all_cases = load_task_config(
        task_dir, runs_override, warmups_override, timeout_override
    )

    solutions_dir = task_dir / "solutions"
    if not solutions_dir.is_dir():
        raise ValueError(f"{rel_task}: missing 'solutions' directory")

    sol_sources = sorted(solutions_dir.rglob("*.cpp"))
    if not sol_sources:
        raise ValueError(f"{rel_task}: no .cpp files found in solutions/")

    cases = [
        c
        for c in all_cases
        if matches_patterns((c.name,), filters.case_includes, filters.case_excludes)
    ]
    solutions: list[tuple[str, Path]] = []
    for src in sol_sources:
        sol_name = src.relative_to(solutions_dir).with_suffix("").as_posix()
        sol_rel = src.relative_to(solutions_dir).as_posix()
        if matches_patterns((sol_name, sol_rel, src.name), filters.sol_includes, filters.sol_excludes):
            solutions.append((sol_name, src))

    return rel_task, cases, solutions


def run_task(
    rel_task: str,
    cases: list[CaseSpec],
    solutions: list[tuple[str, Path]],
    preexec_fn: Callable[[], None],
) -> tuple[dict[str, Any], bool]:
    """Compile, generate inputs, execute benchmarks, and return a JSON report for one task."""
    task_ok = True
    case_reports: list[dict[str, Any]] = []
    temp_base = "/dev/shm" if Path("/dev/shm").is_dir() and os.access("/dev/shm", os.W_OK) else None
    with tempfile.TemporaryDirectory(prefix="library3372_bench_", dir=temp_base) as tmp:
        tmp_path = Path(tmp)
        bin_dir = tmp_path / "bin"
        cases_dir = tmp_path / "cases"
        bin_dir.mkdir()
        cases_dir.mkdir()

        case_files = generate_cases(cases, bin_dir, cases_dir, tmp_path)

        sol_bins: dict[str, Path] = {}
        for idx, (sol_name, src) in enumerate(solutions):
            exe_path = bin_dir / f"sol_{idx}_{src.stem}.out"
            compile_cpp(src, exe_path)
            sol_bins[sol_name] = exe_path

        sol_names = [name for name, _ in solutions]
        for case in cases:
            case_results = run_case(
                sol_names,
                sol_bins,
                case_files[case.name],
                case.runs,
                case.warmups,
                case.timeout_sec,
                preexec_fn,
            )
            if not case_results:
                continue
            case_report, case_ok = build_case_report(case, sol_names, case_results)
            case_reports.append(case_report)
            if not case_ok:
                task_ok = False

    task_report: dict[str, Any] = {
        "task": rel_task,
        "cases": case_reports,
    }
    return task_report, task_ok


def format_float(value: float) -> str:
    """Format a finite float without scientific notation."""
    if not math.isfinite(value):
        return json.dumps(value)
    if value == 0.0:
        return "0.0"
    formatted = format(Decimal(str(value)), "f")
    return formatted if "." in formatted else f"{formatted}.0"


def dumps_json(value: Any, level: int = 0) -> str:
    """Serialize value as 2-space indented JSON without scientific notation for floats."""
    if isinstance(value, dict):
        if not value:
            return "{}"
        child_indent = "  " * (level + 1)
        closing_indent = "  " * level
        items = [
            f"{child_indent}{json.dumps(k)}: {dumps_json(v, level + 1)}"
            for k, v in value.items()
        ]
        return "{\n" + ",\n".join(items) + "\n" + closing_indent + "}"
    if isinstance(value, list):
        if not value:
            return "[]"
        child_indent = "  " * (level + 1)
        closing_indent = "  " * level
        items = [f"{child_indent}{dumps_json(v, level + 1)}" for v in value]
        return "[\n" + ",\n".join(items) + "\n" + closing_indent + "]"
    if isinstance(value, float):
        return format_float(value)
    return json.dumps(value)


def format_filter_mismatch_error(
    filters: FilterSpec,
    any_case_matched: bool,
    any_sol_matched: bool,
) -> str:
    """Describe why active case/solution filters matched no tasks."""
    if not any_case_matched:
        if filters.case_includes:
            return f"No cases matched filter {sorted(set(filters.case_includes))}"
        return "All cases were excluded by --exclude-case"
    if not any_sol_matched:
        if filters.sol_includes:
            return f"No solutions matched filter {sorted(set(filters.sol_includes))}"
        return "All solutions were excluded by --exclude-solution"
    return "No tasks matched both case and solution filters"


def compile_check_one(
    idx: int, source: Path, bin_dir: Path
) -> tuple[Path, str | None, str]:
    """Compile one C++ file into bin_dir and return (source, error_or_none, warnings)."""
    exe_path = bin_dir / f"check_{idx}_{source.stem}.out"
    try:
        warnings = compile_cpp(source, exe_path)
    except RuntimeError as exc:
        return source, str(exc), ""
    return source, None, warnings


def run_compile_only(
    tasks: list[Path],
    runs_override: int | None,
    warmups_override: int | None,
    timeout_override: float | None,
    filters: FilterSpec,
) -> int:
    """Validate task configs and compile all selected generators and solutions."""
    config_errors: list[tuple[str, str]] = []
    sources: list[Path] = []
    seen_sources: set[Path] = set()
    any_case_matched = False
    any_sol_matched = False
    matched_tasks = 0

    for task_dir in tasks:
        try:
            _, cases, solutions = prepare_task(
                task_dir, runs_override, warmups_override, timeout_override, filters
            )
        except Exception as exc:
            config_errors.append((format_task_path(task_dir), str(exc)))
            continue

        if cases:
            any_case_matched = True
        if solutions:
            any_sol_matched = True
        if not cases or not solutions:
            continue

        matched_tasks += 1
        task_sources: list[Path] = [c.generator for c in cases]
        if not filters.case_includes and not filters.case_excludes:
            task_sources.extend(sorted((task_dir / "generators").rglob("*.cpp")))
        task_sources.extend(src for _, src in solutions)

        for src in task_sources:
            resolved = src.resolve()
            if resolved not in seen_sources:
                seen_sources.add(resolved)
                sources.append(src)

    if filters.active and matched_tasks == 0 and not config_errors:
        msg = format_filter_mismatch_error(filters, any_case_matched, any_sol_matched)
        print(f"Error: {msg}", file=sys.stderr)
        return 1

    compile_errors: list[tuple[Path, str]] = []
    compile_warnings: list[tuple[Path, str]] = []
    if sources:
        workers = max(1, min(16, os.cpu_count() or 4))
        print(
            f"Found {len(sources)} .cpp files across {matched_tasks} tasks. "
            "Starting compilation..."
        )
        with tempfile.TemporaryDirectory(prefix="library3372_bench_compile_") as tmp:
            bin_dir = Path(tmp)
            with ThreadPoolExecutor(max_workers=workers) as executor:
                futures = [
                    executor.submit(compile_check_one, idx, src, bin_dir)
                    for idx, src in enumerate(sources)
                ]
                for future in as_completed(futures):
                    src, err, warn = future.result()
                    if err is not None:
                        compile_errors.append((src, err))
                    elif warn:
                        compile_warnings.append((src, warn))

    for task_name, err in config_errors:
        print(f"Task: {task_name}", file=sys.stderr)
        print(f"Error: {err}", file=sys.stderr)
        print("-" * 40, file=sys.stderr)

    for src, warn in sorted(compile_warnings, key=lambda item: item[0]):
        print(f"Warning in {format_task_path(src)}:", file=sys.stderr)
        print(warn, file=sys.stderr)
        print("-" * 40, file=sys.stderr)

    for src, err in sorted(compile_errors, key=lambda item: item[0]):
        print(f"File: {format_task_path(src)}", file=sys.stderr)
        print(err, file=sys.stderr)
        print("-" * 40, file=sys.stderr)

    if config_errors or compile_errors:
        print(
            f"\n[FATAL] {len(config_errors)} task error(s) and "
            f"{len(compile_errors)} compilation error(s) occurred.",
            file=sys.stderr,
        )
        return 1

    if not sources:
        print("No .cpp files found.")
        return 0

    if compile_warnings:
        print(
            f"\n[SUCCESS] All {len(sources)} files compiled successfully "
            f"({len(compile_warnings)} file(s) with warnings)."
        )
    else:
        print(f"\n[SUCCESS] All {len(sources)} files compiled successfully.")
    return 0


@contextmanager
def acquire_benchmark_lock(*, exclusive: bool = True) -> Iterator[None]:
    """Coordinate benchmark and test executions across processes with writer-preference locking."""
    if fcntl is None:
        print(
            "Warning: fcntl is unavailable; proceeding without cross-process lock.",
            file=sys.stderr,
            flush=True,
        )
        yield
        return

    gate_path, runner_path = get_lock_paths()
    if exclusive:
        with gate_path.open("a+") as gate_fp, runner_path.open("a+") as runner_fp:
            waited = False
            try:
                fcntl.flock(gate_fp.fileno(), fcntl.LOCK_EX | fcntl.LOCK_NB)
            except BlockingIOError:
                print(
                    "Waiting for running benchmark/test processes to finish...",
                    file=sys.stderr,
                    flush=True,
                )
                waited = True
                fcntl.flock(gate_fp.fileno(), fcntl.LOCK_EX)
            try:
                try:
                    fcntl.flock(runner_fp.fileno(), fcntl.LOCK_EX | fcntl.LOCK_NB)
                except BlockingIOError:
                    if not waited:
                        print(
                            "Waiting for running benchmark/test processes to finish...",
                            file=sys.stderr,
                            flush=True,
                        )
                    fcntl.flock(runner_fp.fileno(), fcntl.LOCK_EX)
                try:
                    yield
                finally:
                    fcntl.flock(runner_fp.fileno(), fcntl.LOCK_UN)
            finally:
                fcntl.flock(gate_fp.fileno(), fcntl.LOCK_UN)
    else:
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
    parser = argparse.ArgumentParser(description="Run competitive-programming style benchmarks.")
    parser.add_argument(
        "targets",
        nargs="*",
        help="Task or category directories (default: benchmarks/).",
    )
    parser.add_argument("--runs", type=int, default=None, help="Override repetitions per case.")
    parser.add_argument("--warmups", type=int, default=None, help="Override warmup repetitions per case.")
    parser.add_argument("--timeout", type=float, default=None, help="Override timeout in seconds.")
    parser.add_argument(
        "-c",
        "--case",
        action="append",
        default=[],
        help="Filter by case name or glob pattern.",
    )
    parser.add_argument(
        "--exclude-case",
        action="append",
        default=[],
        help="Exclude cases matching name or glob pattern.",
    )
    parser.add_argument(
        "-s",
        "--solution",
        action="append",
        default=[],
        help="Filter by solution name, relative path, or glob pattern.",
    )
    parser.add_argument(
        "--exclude-solution",
        action="append",
        default=[],
        help="Exclude solutions matching name, relative path, or glob pattern.",
    )
    parser.add_argument(
        "--compile-only",
        action="store_true",
        help="Validate task configs and compile generators and solutions without running them.",
    )
    args = parser.parse_args()

    if args.runs is not None and args.runs < 1:
        print("Error: --runs must be >= 1", file=sys.stderr)
        return 1
    if args.warmups is not None and args.warmups < 0:
        print("Error: --warmups must be >= 0", file=sys.stderr)
        return 1
    if args.timeout is not None and (not math.isfinite(args.timeout) or args.timeout <= 0):
        print("Error: --timeout must be > 0", file=sys.stderr)
        return 1

    try:
        tasks = discover_tasks(args.targets)
    except (FileNotFoundError, ValueError) as exc:
        print(f"Error: {exc}", file=sys.stderr)
        return 1

    if not tasks:
        if args.targets:
            print("Error: No task.json found under specified target(s).", file=sys.stderr)
            return 1
        if args.compile_only:
            print("No benchmarks found.")
            return 0
        print(dumps_json({"ok": True, "tasks": []}))
        return 0

    filters = FilterSpec(
        case_includes=tuple(args.case),
        case_excludes=tuple(args.exclude_case),
        sol_includes=tuple(args.solution),
        sol_excludes=tuple(args.exclude_solution),
    )

    if args.compile_only:
        with acquire_benchmark_lock(exclusive=False):
            return run_compile_only(tasks, args.runs, args.warmups, args.timeout, filters)

    with acquire_benchmark_lock():
        solution_preexec = make_solution_preexec(select_pinned_cpu())
        all_ok = True
        any_case_matched = False
        any_sol_matched = False
        any_task_ran = False
        task_reports: list[dict[str, Any]] = []
        for task_dir in tasks:
            try:
                rel_task, cases, solutions = prepare_task(
                    task_dir, args.runs, args.warmups, args.timeout, filters
                )
                if cases:
                    any_case_matched = True
                if solutions:
                    any_sol_matched = True
                if not cases or not solutions:
                    continue

                any_task_ran = True
                task_report, ok = run_task(
                    rel_task, cases, solutions, solution_preexec
                )
                task_reports.append(task_report)
                if not ok:
                    all_ok = False
            except Exception as exc:
                task_reports.append({
                    "task": format_task_path(task_dir),
                    "error": str(exc),
                })
                all_ok = False

    if filters.active and not any_task_ran:
        msg = format_filter_mismatch_error(filters, any_case_matched, any_sol_matched)
        print(f"Error: {msg}", file=sys.stderr)
        if task_reports:
            print(dumps_json({"ok": False, "tasks": task_reports}))
        return 1

    print(dumps_json({"ok": all_ok, "tasks": task_reports}))
    return 0 if all_ok else 1


if __name__ == "__main__":
    sys.exit(main())
