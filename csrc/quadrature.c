#include <stddef.h>
#include <stdint.h>
#include <math.h>

#include "quadrature.h"
#include "numerical_validate.h"



numerical_status trapez(double (*f)(double), size_t n, double a, double b, double *area) {
  if (n == 0 || !all_nonnull(2, f, area) || !isfinite(a) || !isfinite(b)) {
    return NUMERICAL_STATUS_INVALID_ARGUMENT;
  }

  double h = (b - a) / (double)n;
  double area_work = 0.5 * (f(a) + f(b));

  for (size_t i = 1; i < n; i++) {
    area_work += f(a + (double)i * h);
  }

  area_work *= h;

  if (!isfinite(area_work)) {
    return NUMERICAL_STATUS_NUMERICAL_FAILURE;
  }

  *area = area_work;

  return NUMERICAL_STATUS_SUCCESS;
}



numerical_status simpsons(double (*f)(double), size_t n, double a, double b, double *area) {
  if (n == 0 || n % 2 != 0 || !all_nonnull(2, f, area) || !isfinite(a) || !isfinite(b)) {
    return NUMERICAL_STATUS_INVALID_ARGUMENT;
  }

  double h = (b - a) / (double)n;
  double area_work = f(a) + f(b);

  for (size_t i = 1; i <= n/2; i++) {
    area_work += 4.0 * f(a + (2.0*(double)i - 1) * h);
  }

  for (size_t i = 1; i < n/2; i++) {
    area_work += 2.0 * f(a + (2.0*(double)i) * h);
  }

  area_work *= h/3;

  if (!isfinite(area_work)) {
    return NUMERICAL_STATUS_NUMERICAL_FAILURE;
  }

  *area = area_work;

  return NUMERICAL_STATUS_SUCCESS;
}
