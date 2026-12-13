#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <string.h>
#include <time.h>
#include <errno.h>
#include <limits.h>

static unsigned long timeout_ms = 5000;

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <signal.h>
#include <poll.h>
#endif



typedef enum {
  TEST_PASSED,
  TEST_FAILED,
  TEST_CRASHED,
  TEST_LAUNCH_ERROR,
  TEST_RUNNER_ERROR,
  TEST_PROTOCOL_ERROR
} TestOutcome;



typedef struct {
  TestOutcome outcome;
  int assertions;
  int failed_assertions;
  double elapsed_time;
  char message[256];
} TestResult;



typedef struct {
  int total;
  int failed;
  int crashed;
  int launch_errors;
  int runner_errors;
  int protocol_errors;

  long long assertions;
  long long failed_assertions;
} TestResults;



static bool parse_stats(
  const char *line,
  int *assertions,
  int *failed_assertions,
  double *elapsed_time
) {
  int a, f;
  double t;
  char extra;

  if (sscanf(line, "[STATS] %d %d %lf %c", &a, &f, &t, &extra) != 3) {
    return false;
  }

  if (a < 0 || f < 0 || f > a) {
    return false;
  }

  if (!isfinite(t) || t < 0.0) {
    return false;
  }

  *assertions = a;
  *failed_assertions = f;
  *elapsed_time = t;

  return true;
}



static TestOutcome classify_test(
  unsigned long exit_code,
  bool stats_received,
  int failed_assertions
) {
  if (!stats_received) {
    return TEST_PROTOCOL_ERROR;
  }

  if (exit_code == EXIT_SUCCESS && failed_assertions == 0) {
    return TEST_PASSED;
  }

  if (exit_code == EXIT_FAILURE && failed_assertions > 0) {
    return TEST_FAILED;
  }

  return TEST_PROTOCOL_ERROR;
}



static void aggregate_result(
  TestResults *results,
  TestResult result
) {
  results->total++;
  results->assertions += result.assertions;
  results->failed_assertions += result.failed_assertions;

  switch (result.outcome) {
    case TEST_PASSED:
      break;

    case TEST_FAILED:
      results->failed++;
      break;

    case TEST_CRASHED:
      results->crashed++;
      break;

    case TEST_LAUNCH_ERROR:
      results->launch_errors++;
      break;

    case TEST_RUNNER_ERROR:
      results->runner_errors++;
      break;

    case TEST_PROTOCOL_ERROR:
      results->protocol_errors++;
      break;
  }
}



static const char *test_name(const char *path) {
  const char *name = path;

  for (const char *p = path; *p != '\0'; p++) {
    if (*p == '/' || *p == '\\') {
      name = p + 1;
    }
  }

  return name;
}



static void print_test_result(
  const char *name,
  TestResult result
) {
  switch (result.outcome) {
    case TEST_PASSED:
      printf(
        "\033[32m[PASS]\033[0m  %-30s| (%.2f ms)\n",
        name, result.elapsed_time * 1000.0
      );
      break;

    case TEST_FAILED:
      if (result.message[0] != '\0') {
        printf("\033[31m[FAIL]\033[0m  %-30s| %s\n", name, result.message);
        break;
      }
      printf(
        "\033[31m[FAIL]\033[0m  %-30s| (%.2f ms)\n",
        name, result.elapsed_time * 1000.0
      );
      break;

    case TEST_CRASHED:
      printf(
        "\033[31m[CRASH]\033[0m %-30s| %s\n",
        name, result.message
      );
      break;

    case TEST_LAUNCH_ERROR:
    case TEST_RUNNER_ERROR:
    case TEST_PROTOCOL_ERROR:
      printf(
        "\033[31m[ERROR]\033[0m %-30s| %s\n",
        name, result.message
      );
      break;
  }

  fflush(stdout);
}



#ifdef _WIN32

static void windows_error(
  TestResult *result,
  const char *operation,
  DWORD error
) {
  char message[192] = {0};

  DWORD length = FormatMessageA(
    FORMAT_MESSAGE_FROM_SYSTEM |
    FORMAT_MESSAGE_IGNORE_INSERTS,
    NULL,
    error,
    0,
    message,
    (DWORD)sizeof(message),
    NULL
  );

  if (length > 0) {
    while (
      length > 0 &&
      (message[length - 1] == '\n' ||
       message[length - 1] == '\r')
    ) {
      message[--length] = '\0';
    }

    snprintf(
      result->message, sizeof(result->message),
      "%s: %s", operation, message
    );
  } else {
    snprintf(
      result->message, sizeof(result->message),
      "%s: Windows error %lu",
      operation, (unsigned long)error
    );
  }
}



static const char *windows_exception(DWORD exit_code) {
  switch (exit_code) {
    case 0xC0000005UL:
      return "Access violation";

    case 0xC0000006UL:
      return "In-page error";

    case 0xC000001DUL:
      return "Illegal instruction";

    case 0xC000008CUL:
      return "Array bounds exceeded";

    case 0xC000008DUL:
      return "Floating-point denormal operand";

    case 0xC000008EUL:
      return "Floating-point division by zero";

    case 0xC000008FUL:
      return "Floating-point inexact result";

    case 0xC0000090UL:
      return "Floating-point invalid operation";

    case 0xC0000091UL:
      return "Floating-point overflow";

    case 0xC0000092UL:
      return "Floating-point stack check";

    case 0xC0000093UL:
      return "Floating-point underflow";

    case 0xC0000094UL:
      return "Integer division by zero";

    case 0xC0000095UL:
      return "Integer overflow";

    case 0xC0000096UL:
      return "Privileged instruction";

    case 0xC00000FDUL:
      return "Stack overflow";

    case 0xC0000374UL:
      return "Heap corruption";

    case 0xC0000409UL:
      return "Stack buffer overrun or fast-fail";

    case 0x80000003UL:
      return "Breakpoint";

    case 3UL:
      return "Aborted";

    default:
      return NULL;
  }
}



static TestResult run_test(const char *path) {
  TestResult result = {
    .outcome = TEST_RUNNER_ERROR,
    .assertions = 0,
    .failed_assertions = 0,
    .elapsed_time = 0.0,
    .message = ""
  };

  HANDLE pipe_read = NULL;
  HANDLE pipe_write = NULL;

  SECURITY_ATTRIBUTES security = {
    .nLength = sizeof(SECURITY_ATTRIBUTES),
    .lpSecurityDescriptor = NULL,
    .bInheritHandle = TRUE
  };

  if (!CreatePipe(
    &pipe_read,
    &pipe_write,
    &security,
    0
  )) {
    windows_error(&result, "CreatePipe", GetLastError());
    return result;
  }

  if (!SetHandleInformation(
    pipe_read,
    HANDLE_FLAG_INHERIT,
    0
  )) {
    windows_error(
      &result, "SetHandleInformation", GetLastError()
    );

    CloseHandle(pipe_read);
    CloseHandle(pipe_write);

    return result;
  }

  STARTUPINFOA startup = {0};
  PROCESS_INFORMATION process = {0};

  startup.cb = sizeof(startup);
  startup.dwFlags = STARTF_USESTDHANDLES;
  startup.hStdInput = GetStdHandle(STD_INPUT_HANDLE);
  startup.hStdOutput = GetStdHandle(STD_OUTPUT_HANDLE);
  startup.hStdError = pipe_write;

  size_t command_length = strlen(path) + sizeof("\"\" --stats");

  char *command = malloc(command_length);

  if (command == NULL) {
    snprintf(
      result.message, sizeof(result.message),
      "Command line allocation failed"
    );

    CloseHandle(pipe_read);
    CloseHandle(pipe_write);

    return result;
  }

  snprintf(
    command, command_length,
    "\"%s\" --stats", path
  );

  BOOL created = CreateProcessA(
    path,
    command,
    NULL,
    NULL,
    TRUE,
    0,
    NULL,
    NULL,
    &startup,
    &process
  );

  DWORD launch_error = created ? ERROR_SUCCESS : GetLastError();

  free(command);
  CloseHandle(pipe_write);

  if (!created) {
    windows_error(
      &result, "Launch failed", launch_error
    );

    CloseHandle(pipe_read);

    result.outcome = TEST_LAUNCH_ERROR;
    return result;
  }

  CloseHandle(process.hThread);

  char buffer[4096];
  char line[256];

  size_t line_length = 0;

  bool line_overflow = false;
  bool stats_received = false;
  bool duplicate_stats = false;
  bool invalid_output = false;
  bool read_error = false;

  int assertions = 0;
  int failed_assertions = 0;
  double elapsed_time = 0.0;

  ULONGLONG start = GetTickCount64();
  for (;;) {
    if (GetTickCount64() - start >= timeout_ms) goto timed_out;
    DWORD available = 0;
    if (!PeekNamedPipe(pipe_read, NULL, 0, NULL, &available, NULL)) {
      DWORD error = GetLastError();
      if (error != ERROR_BROKEN_PIPE) {
        windows_error(&result, "PeekNamedPipe", error);
        read_error = true;
      }
      break;
    }
    if (available == 0) { Sleep(1); continue; }
    DWORD bytes_read = 0;

    BOOL success = ReadFile(
      pipe_read,
      buffer,
      available < sizeof(buffer) ? available : (DWORD)sizeof(buffer),
      &bytes_read,
      NULL
    );

    if (!success) {
      DWORD error = GetLastError();

      if (error != ERROR_BROKEN_PIPE) {
        windows_error(&result, "ReadFile", error);
        read_error = true;
      }

      break;
    }

    if (bytes_read == 0) {
      break;
    }

    for (DWORD i = 0; i < bytes_read; i++) {
      char c = buffer[i];

      if (c == '\n') {
        if (!line_overflow) {
          if (
            line_length > 0 &&
            line[line_length - 1] == '\r'
          ) {
            line_length--;
          }

          line[line_length] = '\0';

          if (line_length > 0) {
            int a, f;
            double t;

            if (parse_stats(line, &a, &f, &t)) {
              if (stats_received) {
                duplicate_stats = true;
              } else {
                assertions = a;
                failed_assertions = f;
                elapsed_time = t;
                stats_received = true;
              }
            } else {
              invalid_output = true;
            }
          }
        }

        line_length = 0;
        line_overflow = false;

      } else if (c == '\0') {
        invalid_output = true;
        line_overflow = true;

      } else if (!line_overflow) {
        if (line_length < sizeof(line) - 1) {
          line[line_length++] = c;
        } else {
          invalid_output = true;
          line_overflow = true;
        }
      }
    }
  }

  if (line_length > 0 || line_overflow) {
    invalid_output = true;
  }

  ULONGLONG elapsed = GetTickCount64() - start;
  DWORD wait_status = WaitForSingleObject(
    process.hProcess, elapsed >= timeout_ms ? 0 : (DWORD)(timeout_ms - elapsed)
  );
  if (wait_status == WAIT_TIMEOUT) goto timed_out;
  CloseHandle(pipe_read);

  if (wait_status != WAIT_OBJECT_0) {
    if (wait_status == WAIT_FAILED) {
      windows_error(
        &result, "WaitForSingleObject", GetLastError()
      );
    } else {
      snprintf(
        result.message, sizeof(result.message),
        "Unexpected wait status"
      );
    }

    CloseHandle(process.hProcess);
    return result;
  }

  DWORD exit_code;

  if (!GetExitCodeProcess(
    process.hProcess,
    &exit_code
  )) {
    windows_error(
      &result, "GetExitCodeProcess", GetLastError()
    );

    CloseHandle(process.hProcess);
    return result;
  }

  CloseHandle(process.hProcess);

  if (read_error) {
    return result;
  }

  const char *exception = windows_exception(exit_code);

  if (exception != NULL) {
    snprintf(
      result.message, sizeof(result.message),
      "Exception 0x%08lX (%s)",
      (unsigned long)exit_code,
      exception
    );

    result.outcome = TEST_CRASHED;
    return result;
  }

  if (duplicate_stats) {
    snprintf(
      result.message, sizeof(result.message),
      "Duplicate statistics"
    );

    result.outcome = TEST_PROTOCOL_ERROR;
    return result;
  }

  if (invalid_output) {
    snprintf(
      result.message, sizeof(result.message),
      "Unexpected stderr output"
    );

    result.outcome = TEST_PROTOCOL_ERROR;
    return result;
  }

  result.outcome = classify_test(
    exit_code,
    stats_received,
    failed_assertions
  );

  if (result.outcome == TEST_PROTOCOL_ERROR) {
    snprintf(
      result.message, sizeof(result.message),
      "Invalid test protocol"
    );

    return result;
  }

  result.assertions = assertions;
  result.failed_assertions = failed_assertions;
  result.elapsed_time = elapsed_time;

  return result;

timed_out:
  if (TerminateProcess(process.hProcess, 1) ||
      WaitForSingleObject(process.hProcess, 0) == WAIT_OBJECT_0) {
    WaitForSingleObject(process.hProcess, INFINITE);
    result.outcome = TEST_FAILED;
    strcpy(result.message, "Timed out");
  } else {
    windows_error(&result, "TerminateProcess", GetLastError());
  }
  CloseHandle(pipe_read);
  CloseHandle(process.hProcess);
  return result;
}

#else

#define CHILD_SETUP_ERROR 126
#define CHILD_EXEC_ERROR  127

static TestResult run_test(const char *path) {
  TestResult result = {
    .outcome = TEST_RUNNER_ERROR,
    .assertions = 0,
    .failed_assertions = 0,
    .elapsed_time = 0.0,
    .message = ""
  };

  int pipefd[2];

  if (pipe(pipefd) == -1) {
    snprintf(
      result.message, sizeof(result.message),
      "pipe: %s", strerror(errno)
    );

    return result;
  }

  pid_t pid = fork();

  if (pid == -1) {
    snprintf(
      result.message, sizeof(result.message),
      "fork: %s", strerror(errno)
    );

    close(pipefd[0]);
    close(pipefd[1]);

    result.outcome = TEST_LAUNCH_ERROR;
    return result;
  }

  if (pid == 0) {
    close(pipefd[0]);

    if (dup2(pipefd[1], STDERR_FILENO) == -1) {
      _exit(CHILD_SETUP_ERROR);
    }

    if (pipefd[1] != STDERR_FILENO) {
      close(pipefd[1]);
    }

    char *child_argv[] = {
      (char *)path,
      "--stats",
      NULL
    };

    execv(path, child_argv);

    _exit(CHILD_EXEC_ERROR);
  }

  close(pipefd[1]);

  char buffer[4096], line[256];
  size_t line_length = 0;
  bool line_overflow = false, stats_received = false;
  bool duplicate_stats = false, invalid_output = false;
  int assertions = 0, failed_assertions = 0;
  double elapsed_time = 0.0;
  int status;
  bool eof = false;
  struct timespec start, now;
  if (clock_gettime(CLOCK_MONOTONIC, &start) != 0) {
    snprintf(result.message, sizeof(result.message), "clock_gettime: %s", strerror(errno));
    goto cleanup;
  }
  for (;;) {
    if (clock_gettime(CLOCK_MONOTONIC, &now) != 0) {
      snprintf(result.message, sizeof(result.message), "clock_gettime: %s", strerror(errno));
      goto cleanup;
    }
    double ms = (now.tv_sec - start.tv_sec) * 1000.0 +
                (now.tv_nsec - start.tv_nsec) / 1e6;
    if (ms >= timeout_ms) {
      result.outcome = TEST_FAILED;
      strcpy(result.message, "Timed out");
      goto cleanup;
    }
    int delay = (timeout_ms - ms < 9.0) ? (int)(timeout_ms - ms + 1.0) : 10;
    if (eof) {
      pid_t waited = waitpid(pid, &status, WNOHANG);
      if (waited == pid) break;
      if (waited == -1 && errno != EINTR) {
        snprintf(result.message, sizeof(result.message), "waitpid: %s", strerror(errno));
        close(pipefd[0]);
        return result;
      }
      poll(NULL, 0, delay);
      continue;
    }
    struct pollfd fd = { .fd = pipefd[0], .events = POLLIN };
    int ready = poll(&fd, 1, delay);
    if (ready == 0 || (ready < 0 && errno == EINTR)) continue;
    if (ready < 0) {
      snprintf(result.message, sizeof(result.message), "poll: %s", strerror(errno));
      goto cleanup;
    }
    ssize_t n = read(pipefd[0], buffer, sizeof(buffer));
    if (n < 0 && errno == EINTR) continue;
    if (n < 0) {
      snprintf(result.message, sizeof(result.message), "read: %s", strerror(errno));
      goto cleanup;
    }
    if (n == 0) { eof = true; continue; }
    size_t bytes_read = (size_t)n;
    for (size_t i = 0; i < bytes_read; i++) {
      char c = buffer[i];

      if (c == '\n') {
        if (!line_overflow) {
          if (
            line_length > 0 &&
            line[line_length - 1] == '\r'
          ) {
            line_length--;
          }

          line[line_length] = '\0';

          if (line_length > 0) {
            int a, f;
            double t;

            if (parse_stats(line, &a, &f, &t)) {
              if (stats_received) {
                duplicate_stats = true;
              } else {
                assertions = a;
                failed_assertions = f;
                elapsed_time = t;
                stats_received = true;
              }
            } else {
              invalid_output = true;
            }
          }
        }

        line_length = 0;
        line_overflow = false;

      } else if (c == '\0') {
        invalid_output = true;
        line_overflow = true;

      } else if (!line_overflow) {
        if (line_length < sizeof(line) - 1) {
          line[line_length++] = c;
        } else {
          invalid_output = true;
          line_overflow = true;
        }
      }
    }
  }

  if (line_length > 0 || line_overflow) invalid_output = true;
  close(pipefd[0]);
  goto completed;

cleanup:
  if (kill(pid, SIGKILL) == -1 && errno != ESRCH) {
    result.outcome = TEST_RUNNER_ERROR;
    snprintf(result.message, sizeof(result.message), "kill: %s", strerror(errno));
    close(pipefd[0]);
    return result;
  }
  close(pipefd[0]);
  while (waitpid(pid, NULL, 0) == -1 && errno == EINTR) {}
  return result;

completed:
  if (WIFSIGNALED(status)) {
    int signal_number = WTERMSIG(status);

    snprintf(
      result.message, sizeof(result.message),
      "Signal %d (%s)",
      signal_number,
      strsignal(signal_number)
    );

    result.outcome = TEST_CRASHED;
    return result;
  }

  if (!WIFEXITED(status)) {
    snprintf(
      result.message, sizeof(result.message),
      "Unexpected process status"
    );

    return result;
  }

  int exit_code = WEXITSTATUS(status);

  if (exit_code == CHILD_SETUP_ERROR) {
    snprintf(
      result.message, sizeof(result.message),
      "Child setup failed"
    );

    result.outcome = TEST_RUNNER_ERROR;
    return result;
  }

  if (exit_code == CHILD_EXEC_ERROR) {
    snprintf(
      result.message, sizeof(result.message),
      "Launch failed"
    );

    result.outcome = TEST_LAUNCH_ERROR;
    return result;
  }

  if (duplicate_stats) {
    snprintf(
      result.message, sizeof(result.message),
      "Duplicate statistics"
    );

    result.outcome = TEST_PROTOCOL_ERROR;
    return result;
  }

  if (invalid_output) {
    snprintf(
      result.message, sizeof(result.message),
      "Unexpected stderr output"
    );

    result.outcome = TEST_PROTOCOL_ERROR;
    return result;
  }

  result.outcome = classify_test(
    exit_code,
    stats_received,
    failed_assertions
  );

  if (result.outcome == TEST_PROTOCOL_ERROR) {
    snprintf(
      result.message, sizeof(result.message),
      "Invalid test protocol"
    );

    return result;
  }

  result.assertions = assertions;
  result.failed_assertions = failed_assertions;
  result.elapsed_time = elapsed_time;

  return result;
}

#endif



int main(int argc, char *argv[]) {
  int first = 1;
  if (argc > 1 && strcmp(argv[1], "--timeout") == 0) {
    char *end;
    errno = 0;
    unsigned long value = argc > 2 ? strtoul(argv[2], &end, 10) : 0;
    if (argc < 3 || argv[2][0] < '0' || argv[2][0] > '9' ||
        *end || errno || value == 0 || value > INT_MAX) {
      fprintf(stderr, "Invalid timeout (positive milliseconds required)\n");
      return EXIT_FAILURE;
    }
    timeout_ms = value;
    first = 3;
  }
  if (argc <= first) {
    fprintf(stderr, "Usage: %s [--timeout ms] <test> [test ...]\n", argv[0]);
    return EXIT_FAILURE;
  }

  TestResults results = {0};
  struct timespec start, end;

  if (clock_gettime(CLOCK_MONOTONIC, &start) != 0) {
    perror("clock_gettime");
    return EXIT_FAILURE;
  }

  for (int i = first; i < argc; i++) {
    TestResult result = run_test(argv[i]);

    print_test_result(test_name(argv[i]), result);
    aggregate_result(&results, result);
  }

  if (clock_gettime(CLOCK_MONOTONIC, &end) != 0) {
    perror("clock_gettime");
    return EXIT_FAILURE;
  }

  double elapsed_time =
    (end.tv_sec - start.tv_sec) +
    (end.tv_nsec - start.tv_nsec) / 1e9;

  int passed = results.total
    - results.failed
    - results.crashed
    - results.launch_errors
    - results.runner_errors
    - results.protocol_errors;

  long long passed_assertions =
    results.assertions - results.failed_assertions;

  printf(
    "\n"
    "--------------------------------------------------\n"
    "\033[33m[SUMMARY]\033[0m Tests passed:       %d/%d\n"
    "\033[33m[SUMMARY]\033[0m Assertions passed:  %lld/%lld\n"
    "\033[33m[SUMMARY]\033[0m Tests failed:       %d\n"
    "\033[33m[SUMMARY]\033[0m Tests crashed:      %d\n"
    "\033[33m[SUMMARY]\033[0m Launch errors:      %d\n"
    "\033[33m[SUMMARY]\033[0m Runner errors:      %d\n"
    "\033[33m[SUMMARY]\033[0m Protocol errors:    %d\n"
    "\033[33m[TIME]\033[0m    Elapsed time:       %.2f seconds\n"
    "--------------------------------------------------\n\n",
    passed,
    results.total,
    passed_assertions,
    results.assertions,
    results.failed,
    results.crashed,
    results.launch_errors,
    results.runner_errors,
    results.protocol_errors,
    elapsed_time
  );

  if (passed != results.total) {
    printf("\033[31m[FAIL]\033[0m C test suite failed.\n\n");
    return EXIT_FAILURE;
  }

  printf("\033[32m[PASS]\033[0m C test suite passed.\n\n");
  return EXIT_SUCCESS;
}
