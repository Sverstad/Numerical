#include <stddef.h>
#include <stdint.h>
#include <math.h>

#include "numerical_status.h"
#include "numerical_validate.h"



numerical_status trapez(double (*f)(double), size_t n, double a, double b, double *area) {
  if (n == 0 || !all_nonnull(2, f, area) || !isfinite(a) || !isfinite(b)) {
    return NUMERICAL_STATUS_INVALID_ARGUMENT;
  }

  double h = (b - a) / (double)n;
  *area = 0.5 * (f(a) + f(b));

  for (size_t i = 1; i < n; i++) {
    *area += f(a + (double)i * h);
  }

  *area *= h;

  if (!isfinite(*area)) {
    return NUMERICAL_STATUS_NUMERICAL_FAILURE;
  }

  return NUMERICAL_STATUS_SUCCESS;
}



numerical_status simpsons(double (*f)(double), size_t n, double a, double b, double *area) {
  if (n == 0 || n % 2 != 0 || !all_nonnull(2, f, area) || !isfinite(a) || !isfinite(b)) {
    return NUMERICAL_STATUS_INVALID_ARGUMENT;
  }

  double h = (b - a) / (double)n;
  *area = f(a) + f(b);

  for (size_t i = 1; i <= n/2; i++) {
    *area += 4.0 * f(a + (2.0*(double)i - 1) * h);
  }

  for (size_t i = 1; i < n/2; i++) {
    *area += 2.0 * f(a + (2.0*(double)i) * h);
  }

  *area *= h/3;

  if (!isfinite(*area)) {
    return NUMERICAL_STATUS_NUMERICAL_FAILURE;
  }

  return NUMERICAL_STATUS_SUCCESS;
}
