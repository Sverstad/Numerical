#ifndef TEST_UTILS_H
#define TEST_UTILS_H

#include <math.h>
#include <assert.h>

#define TOL 1e-10



static inline int nearly_equal(double a, double b) {
  return fabs(a - b) <= TOL * fmax(1.0, fmax(fabs(a), fabs(b)));
}



static inline void assert_array_equal(
  const double *actual,
  const double *expected,
  size_t size
) {
  for (size_t i = 0; i < size; ++i) {
    assert(actual[i] == expected[i]);
  }
}



static inline void assert_array_nearly_equal(
  const double *actual,
  const double *expected,
  size_t size
) {
  for (size_t i = 0; i < size; ++i) {
    assert(nearly_equal(actual[i], expected[i]));
  }
}

#endif
