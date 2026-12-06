#ifndef TEST_UTILS_H
#define TEST_UTILS_H

#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <stdbool.h>
#include <math.h>

#ifndef TOL
#define TOL 1e-10
#endif

extern int fails;
extern char *algorithm;

#ifndef TEST_NAME
#define TEST_NAME __FILE__
#endif



static inline int nearly_equal(double a, double b) {
  return fabs(a - b) <= TOL * fmax(1.0, fmax(fabs(a), fabs(b)));
}



#define TEST_ASSERT(statement) do { \
  bool _statement = (statement); \
  \
  if (!_statement) { \
    fprintf(stderr, \
      "[FAIL] %s:%d\n" \
      "       Suite:     %s\n" \
      "       Algorithm: %s\n" \
      "       Expected:  true\n" \
      "       Actual:    false\n", \
      TEST_NAME, __LINE__, __func__, algorithm \
    ); \
    fails++; \
  } \
} while (0)



#define TEST_ASSERT_NEAR(actual, expected) do { \
  double _actual = (actual); \
  double _expected = (expected); \
\
  if (!nearly_equal(_actual, _expected)) { \
    fprintf(stderr, \
      "[FAIL] %s:%d\n" \
      "       Suite:     %s\n" \
      "       Algorithm: %s\n" \
      "       Expected:  %.15g\n" \
      "       Actual:    %.15g\n", \
      TEST_NAME, __LINE__, __func__, algorithm, \
      _expected, _actual \
    ); \
    fails++; \
  } \
} while (0)



#define TEST_ASSERT_EQUAL(actual, expected) do { \
  double _actual = (actual); \
  double _expected = (expected); \
\
  if (_actual != _expected) { \
    fprintf(stderr, \
      "[FAIL] %s:%d\n" \
      "       Suite:     %s\n" \
      "       Algorithm: %s\n" \
      "       Expected:  %.15g\n" \
      "       Actual:    %.15g\n", \
      TEST_NAME, __LINE__, __func__, algorithm, \
      _expected, _actual \
    ); \
    fails++; \
  } \
} while (0)



#define TEST_ASSERT_ARRAY_EQUAL(actual, expected, size) do { \
  size_t _size = (size); \
  const double *_actual_ptr = (actual); \
  const double *_expected_ptr = (expected); \
  \
  for (size_t i = 0; i < _size; i++) { \
    double _actual = _actual_ptr[i]; \
    double _expected = _expected_ptr[i]; \
    \
    if (_actual != _expected) { \
      fprintf(stderr, \
        "[FAIL] %s:%d\n" \
        "       Suite:     %s\n" \
        "       Algorithm: %s\n" \
        "       Expected:  %.15g\n" \
        "       Actual:    %.15g\n", \
        TEST_NAME, __LINE__, __func__, algorithm, \
        _expected, _actual \
      ); \
      fails++; \
    } \
  } \
} while (0)



#define TEST_ASSERT_ARRAY_NEARLY_EQUAL(actual, expected, size) do { \
  size_t _size = (size); \
  const double *_actual_ptr = (actual); \
  const double *_expected_ptr = (expected); \
  \
  for (size_t i = 0; i < _size; i++) { \
    double _actual = _actual_ptr[i]; \
    double _expected = _expected_ptr[i]; \
    \
    if (!nearly_equal(_actual, _expected)) { \
      fprintf(stderr, \
        "[FAIL] %s:%d\n" \
        "       Suite:     %s\n" \
        "       Algorithm: %s\n" \
        "       Expected:  %.15g\n" \
        "       Actual:    %.15g\n", \
        TEST_NAME, __LINE__, __func__, algorithm, \
        _expected, _actual \
      ); \
      fails++; \
    } \
  } \
} while (0)

#endif
