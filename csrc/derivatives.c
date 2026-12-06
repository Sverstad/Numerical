#include <stddef.h>
#include <stdint.h>
#include <math.h>

#include "derivatives.h"
#include "numerical_validate.h"



numerical_status three_point_first(double (*f)(double), double x, double h, double *derivative) {
  if (!all_nonnull(2, f, derivative) || !isfinite(x) || !isfinite(h) || h <= 0) {
    return NUMERICAL_STATUS_INVALID_ARGUMENT;
  }

  double derivative_work = (f(x + h) - f(x - h)) / (2*h);

  if (!isfinite(derivative_work)) {
    return NUMERICAL_STATUS_NUMERICAL_FAILURE;
  }

  *derivative = derivative_work;

  return NUMERICAL_STATUS_SUCCESS;
}



numerical_status three_point_second(double (*f)(double), double x, double h, double *derivative) {
  if (!all_nonnull(2, f, derivative) || !isfinite(x) || !isfinite(h) || h <= 0) {
    return NUMERICAL_STATUS_INVALID_ARGUMENT;
  }

  double derivative_work = (f(x + h) + f(x - h) - 2*f(x)) / (h*h);

  if (!isfinite(derivative_work)) {
    return NUMERICAL_STATUS_NUMERICAL_FAILURE;
  }

  *derivative = derivative_work;

  return NUMERICAL_STATUS_SUCCESS;
}
