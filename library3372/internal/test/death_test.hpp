// Repository: Library3372
// File: library3372/internal/test/death_test.hpp
// URL: https://github.com/prime3372/Library3372/blob/main/library3372/internal/test/death_test.hpp
// Author: prime3372
// License: CC0 1.0 Universal

#ifndef LIBRARY3372_LIBRARY3372_INTERNAL_TEST_DEATH_TEST_HPP_
#define LIBRARY3372_LIBRARY3372_INTERNAL_TEST_DEATH_TEST_HPP_

#ifdef _WIN32
#include <windows.h>
#ifdef min
#undef min
#endif
#ifdef max
#undef max
#endif
#else
#include <fcntl.h>
#include <sys/wait.h>
#include <unistd.h>
#endif

#include <cassert>
#include <csignal>
#include <cstdio>
#include <cstdlib>
#include <string>

namespace library3372::internal {

#ifdef _WIN32
namespace internal_death_test {

inline int parse_death_test_target() {
  const char* env = std::getenv("LIBRARY3372_DEATH_TEST_INDEX");
  if (env == nullptr || env[0] == '\0') return -1;
  char* end = nullptr;
  long val = std::strtol(env, &end, 10);
  if (end == env || *end != '\0' || val < 0) return -1;
  return (int)val;
}

inline int death_test_target_index() {
  static const int target_index = parse_death_test_target();
  return target_index;
}

inline int next_death_test_index() {
  static int current_index = 0;
  return current_index++;
}

inline void win_sigabrt_handler(int) { std::_Exit(77); }

}  // namespace internal_death_test

template <typename F> void expect_abort(F&& f) {
  int target_index = internal_death_test::death_test_target_index();
  int idx = internal_death_test::next_death_test_index();

  if (target_index >= 0) {
    if (idx != target_index) return;
    SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    _set_abort_behavior(0, _WRITE_ABORT_MSG | _CALL_REPORTFAULT);
    std::signal(SIGABRT, internal_death_test::win_sigabrt_handler);
    f();
    std::_Exit(0);
  }

  wchar_t exe_path[32768];
  DWORD path_len = GetModuleFileNameW(nullptr, exe_path, 32768);
  assert(path_len > 0 && path_len < 32768);

  SECURITY_ATTRIBUTES sa{};
  sa.nLength = sizeof(sa);
  sa.bInheritHandle = TRUE;
  HANDLE nul =
      CreateFileW(L"NUL", GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE,
                  &sa, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
  assert(nul != INVALID_HANDLE_VALUE);

  std::string idx_str = std::to_string(idx);
  assert(SetEnvironmentVariableA("LIBRARY3372_DEATH_TEST_INDEX",
                                 idx_str.c_str()) != 0);

  STARTUPINFOW si{};
  si.cb = sizeof(si);
  si.dwFlags = STARTF_USESTDHANDLES;
  si.hStdInput = GetStdHandle(STD_INPUT_HANDLE);
  si.hStdOutput = nul;
  si.hStdError = nul;

  PROCESS_INFORMATION pi{};
  BOOL ok = CreateProcessW(exe_path, nullptr, nullptr, nullptr, TRUE, 0,
                           nullptr, nullptr, &si, &pi);
  SetEnvironmentVariableA("LIBRARY3372_DEATH_TEST_INDEX", nullptr);
  CloseHandle(nul);
  assert(ok != 0);

  assert(WaitForSingleObject(pi.hProcess, INFINITE) == WAIT_OBJECT_0);
  DWORD exit_code = 0;
  assert(GetExitCodeProcess(pi.hProcess, &exit_code) != 0);
  CloseHandle(pi.hThread);
  CloseHandle(pi.hProcess);
  assert(exit_code == 77);
}
#else
inline void sigabrt_handler(int) { _exit(77); }

template <typename F> void expect_abort(F&& f) {
  std::fflush(nullptr);
  pid_t pid = fork();
  assert(pid >= 0);
  if (pid == 0) {
    int devnull = open("/dev/null", O_WRONLY);
    if (devnull >= 0) {
      dup2(devnull, STDOUT_FILENO);
      dup2(devnull, STDERR_FILENO);
      if (devnull > STDERR_FILENO) close(devnull);
    }
    struct sigaction sa{};
    sa.sa_handler = sigabrt_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGABRT, &sa, nullptr);
    f();
    _exit(0);
  }
  int status = 0;
  assert(waitpid(pid, &status, 0) == pid);
  assert(WIFEXITED(status) && WEXITSTATUS(status) == 77);
}
#endif

}  // namespace library3372::internal

#endif  // LIBRARY3372_LIBRARY3372_INTERNAL_TEST_DEATH_TEST_HPP_
