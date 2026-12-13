#ifndef TEST_UTILS_H
#define TEST_UTILS_H

#define _POSIX_C_SOURCE 199309L

#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <stdbool.h>
#include <math.h>
#include <string.h>
#include <time.h>

#ifndef TOL
#define TOL 1e-10
#endif

typedef struct {
  int total;
  int failed;
} TestStats;

extern TestStats stats;

#ifndef TEST_NAME
#define TEST_NAME __FILE__
#endif



static inline int nearly_equal(double a, double b) {
  if (!isfinite(a) || !isfinite(b)) {
    return 0;
  }

  return fabs(a - b) <= TOL * fmax(1.0, fmax(fabs(a), fabs(b)));
}



#define TEST_ASSERT(statement) do { \
  stats.total++; \
  bool _statement = (statement); \
  \
  if (!_statement) { \
    printf( \
      "\n\033[31m[FAIL]\033[0m %s:%d\n" \
      "       Suite:      %s\n" \
      "       Algorithm:  %s\n" \
      "       Expression: %s\n\n", \
      TEST_NAME, __LINE__, __func__, algorithm, #statement \
    ); \
    stats.failed++; \
  } \
} while (0)



#define TEST_ASSERT_NEAR(actual, expected) do { \
  stats.total++; \
  double _actual = (actual); \
  double _expected = (expected); \
\
  if (!nearly_equal(_actual, _expected)) { \
    printf( \
      "\n\033[31m[FAIL]\033[0m %s:%d\n" \
      "       Suite:     %s\n" \
      "       Algorithm: %s\n" \
      "       Expected:  %.17g\n" \
      "       Actual:    %.17g\n\n", \
      TEST_NAME, __LINE__, __func__, algorithm, \
      _expected, _actual \
    ); \
    stats.failed++; \
  } \
} while (0)



#define TEST_ASSERT_EQUAL(actual, expected) do { \
  stats.total++; \
  double _actual = (actual); \
  double _expected = (expected); \
\
  if (_actual != _expected) { \
    printf( \
      "\n\033[31m[FAIL]\033[0m %s:%d\n" \
      "       Suite:     %s\n" \
      "       Algorithm: %s\n" \
      "       Expected:  %.17g\n" \
      "       Actual:    %.17g\n\n", \
      TEST_NAME, __LINE__, __func__, algorithm, \
      _expected, _actual \
    ); \
    stats.failed++; \
  } \
} while (0)



#define TEST_ASSERT_ARRAY_EQUAL(actual, expected, size) do { \
  size_t _size = (size); \
  const double *_actual_ptr = (actual); \
  const double *_expected_ptr = (expected); \
  \
  for (size_t i = 0; i < _size; i++) { \
    stats.total++; \
    double _actual = _actual_ptr[i]; \
    double _expected = _expected_ptr[i]; \
    \
    if (_actual != _expected) { \
      printf( \
        "\n\033[31m[FAIL]\033[0m %s:%d\n" \
        "       Suite:     %s\n" \
        "       Algorithm: %s\n" \
        "       Index:     %zu\n" \
        "       Expected:  %.17g\n" \
        "       Actual:    %.17g\n\n", \
        TEST_NAME, __LINE__, __func__, algorithm, \
        i, _expected, _actual \
      ); \
      stats.failed++; \
    } \
  } \
} while (0)



#define TEST_ASSERT_ARRAY_NEAR(actual, expected, size) do { \
  size_t _size = (size); \
  const double *_actual_ptr = (actual); \
  const double *_expected_ptr = (expected); \
  \
  for (size_t i = 0; i < _size; i++) { \
    stats.total++; \
    double _actual = _actual_ptr[i]; \
    double _expected = _expected_ptr[i]; \
    \
    if (!nearly_equal(_actual, _expected)) { \
      printf( \
        "\n\033[31m[FAIL]\033[0m %s:%d\n" \
        "       Suite:     %s\n" \
        "       Algorithm: %s\n" \
        "       Index:     %zu\n" \
        "       Expected:  %.17g\n" \
        "       Actual:    %.17g\n\n", \
        TEST_NAME, __LINE__, __func__, algorithm, \
        i, _expected, _actual \
      ); \
      stats.failed++; \
    } \
  } \
} while (0)



#define TEST_START() \
  struct timespec start, end; \
  bool show_stats = (argc > 1 && strcmp(argv[1], "--stats") == 0); \
  clock_gettime(CLOCK_MONOTONIC, &start)


#define TEST_END() \
  clock_gettime(CLOCK_MONOTONIC, &end); \
  double elapsed_time = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9; \
  \
  if (show_stats) { \
    fprintf(stderr, "\n[STATS] %d %d %.17g\n", stats.total, stats.failed, elapsed_time); \
    return stats.failed > 0 ? EXIT_FAILURE : EXIT_SUCCESS; \
  } \
  \
  if (stats.failed > 0) { \
    printf("\033[31m[FAIL]\033[0m  %-30s| (%.2f ms)\n", TEST_NAME, elapsed_time * 1000.0); \
    return EXIT_FAILURE; \
  } \
  \
  printf("\033[32m[PASS]\033[0m  %-30s| (%.2f ms)\n", TEST_NAME, elapsed_time * 1000.0); \
  return EXIT_SUCCESS;

#endif
