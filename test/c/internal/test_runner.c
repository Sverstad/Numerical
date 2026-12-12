#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#ifdef _WIN32
#include <string.h>
#include <windows.h>
#else
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#endif


typedef struct {
  int total;
  int failed;
  int launch_errors;

  long long assertions;
  long long failed_assertions;
} TestResults;


#ifdef _WIN32

static int run_test(const char *path, TestResults *results) {
  SECURITY_ATTRIBUTES sa = {0};
  sa.nLength = sizeof(sa);
  sa.bInheritHandle = TRUE;

  HANDLE read_pipe;
  HANDLE write_pipe;

  if (!CreatePipe(&read_pipe, &write_pipe, &sa, 0)) {
    fprintf(stderr, "CreatePipe failed: %lu\n", GetLastError());
    return -1;
  }

  SetHandleInformation(read_pipe, HANDLE_FLAG_INHERIT, 0);

  STARTUPINFOA startup = {0};
  startup.cb = sizeof(startup);
  startup.dwFlags = STARTF_USESTDHANDLES;
  startup.hStdOutput = GetStdHandle(STD_OUTPUT_HANDLE);
  startup.hStdError = write_pipe;
  startup.hStdInput = GetStdHandle(STD_INPUT_HANDLE);

  PROCESS_INFORMATION process = {0};

  size_t cmd_len = strlen(path) + 16;
  char *cmdline = malloc(cmd_len);

  if (cmdline == NULL) {
    CloseHandle(read_pipe);
    CloseHandle(write_pipe);
    return -1;
  }

  snprintf(cmdline, cmd_len, "\"%s\" --stats", path);

  BOOL created = CreateProcessA(
    NULL,
    cmdline,
    NULL,
    NULL,
    TRUE,
    0,
    NULL,
    NULL,
    &startup,
    &process
  );

  free(cmdline);

  CloseHandle(write_pipe);

  if (!created) {
    fprintf(stderr, "CreateProcess failed: %lu\n", GetLastError());
    CloseHandle(read_pipe);
    return -1;
  }

  char buffer[4096];
  char line[4096];
  size_t line_len = 0;

  int assertions = 0;
  int failed_assertions = 0;

  DWORD bytes_read;

  while (ReadFile(read_pipe, buffer, sizeof(buffer), &bytes_read, NULL) && bytes_read > 0) {

    for (DWORD i = 0; i < bytes_read; i++) {
      if (buffer[i] == '\n' || line_len == sizeof(line) - 1) {
        line[line_len] = '\0';

        int a, f;
        if (sscanf(line, "[STATS] %d %d", &a, &f) == 2) {
          assertions = a;
          failed_assertions = f;
        }

        line_len = 0;
      } else {
        line[line_len++] = buffer[i];
      }
    }
  }

  if (line_len > 0) {
    line[line_len] = '\0';

    int a, f;
    if (sscanf(line, "[STATS] %d %d", &a, &f) == 2) {
      assertions = a;
      failed_assertions = f;
    }
  }

  CloseHandle(read_pipe);

  WaitForSingleObject(process.hProcess, INFINITE);

  DWORD exit_code = 0;
  GetExitCodeProcess(process.hProcess, &exit_code);

  CloseHandle(process.hThread);
  CloseHandle(process.hProcess);

  results->total++;
  results->assertions += assertions;
  results->failed_assertions += failed_assertions;

  if (exit_code != EXIT_SUCCESS) {
    results->failed++;
    return 1;
  }

  return 0;
}

#else

static int run_test(const char *path, TestResults *results) {
  int pipefd[2];

  if (pipe(pipefd) == -1) {
    perror("pipe");
    return -1;
  }

  pid_t pid = fork();

  if (pid == -1) {
    perror("fork");
    close(pipefd[0]);
    close(pipefd[1]);
    return -1;
  }

  if (pid == 0) {
    close(pipefd[0]);

    if (dup2(pipefd[1], STDERR_FILENO) == -1) {
      _exit(127);
    }

    close(pipefd[1]);

    char *child_argv[] = {
      (char *)path,
      "--stats",
      NULL
    };

    execv(path, child_argv);

    perror("execv");
    _exit(127);
  }

  close(pipefd[1]);

  FILE *stream = fdopen(pipefd[0], "r");

  if (stream == NULL) {
    perror("fdopen");
    close(pipefd[0]);
    waitpid(pid, NULL, 0);
    return -1;
  }

  char *line = NULL;
  size_t capacity = 0;

  int assertions = 0;
  int failed_assertions = 0;

  while (getline(&line, &capacity, stream) != -1) {
    if(sscanf(
      line,
      "[STATS] %d %d",
      &assertions,
      &failed_assertions
    ) != 2) {

    }
  }

  free(line);
  fclose(stream);

  int status;

  if (waitpid(pid, &status, 0) == -1) {
    perror("waitpid");
    return -1;
  }

  results->total++;
  results->assertions += assertions;
  results->failed_assertions += failed_assertions;

  if (!WIFEXITED(status) || WEXITSTATUS(status) != EXIT_SUCCESS) {
    results->failed++;
    return 1;
  }

  return 0;
}

#endif



int main(int argc, char **argv) {
  TestResults results = {0};

  struct timespec start, end;
  clock_gettime(CLOCK_MONOTONIC, &start);

  for (int i = 1; i < argc; i++) {
    int result = run_test(argv[i], &results);

    if (result == -1) {
      results.launch_errors++;
    }
  }
  
  clock_gettime(CLOCK_MONOTONIC, &end);
  double elapsed_time = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;

  printf(
    "--------------------------------------------------\n"
    "\033[33m[SUMMARY]\033[0m %i/%i tests passed, %i failed\n"
    "\033[33m[SUMMARY]\033[0m %lld/%lld assertions passed, %lld failed\n"
    "\033[33m[SUMMARY]\033[0m %i tests failed to launch\n"
    "\033[33m[TIME]\033[0m    %.2f seconds\n"
    "--------------------------------------------------\n",
    results.total-results.failed, results.total+results.launch_errors, results.failed,
    results.assertions-results.failed_assertions, results.assertions, results.failed_assertions,
    results.launch_errors,
    elapsed_time
  );

  if (results.failed > 0 || results.launch_errors > 0) {
    printf("\n\033[31m[ERROR]\033[0m C test suite failed.\n\n");
    return EXIT_FAILURE;
  }

  printf("\n\033[32m[SUCCESS]\033[0m All C tests passed.\n\n");
  return EXIT_SUCCESS;
}
