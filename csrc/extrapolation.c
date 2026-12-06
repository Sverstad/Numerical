#include <stddef.h>
#include <stdint.h>
#include <math.h>

#include "extrapolation.h"
#include "numerical_validate.h"



numerical_status richardson(double d1, double d2, double *extrapolation) {
  if (extrapolation == NULL || !isfinite(d1) || !isfinite(d2)) {
    return NUMERICAL_STATUS_INVALID_ARGUMENT;
  }

  double extrapolation_work = (4.0*d1 - d2) / 3.0;

  if (!isfinite(extrapolation_work)) {
    return NUMERICAL_STATUS_NUMERICAL_FAILURE;
  }

  *extrapolation = extrapolation_work;

  return NUMERICAL_STATUS_SUCCESS;
}



numerical_status romberg(double d1, double d2, unsigned k, double *extrapolation) {
  if (extrapolation == NULL || !isfinite(d1) || !isfinite(d2) || k == 0) {
    return NUMERICAL_STATUS_INVALID_ARGUMENT;
  }

  double power = pow(4.0, k);
  double extrapolation_work = (power*d1 - d2) / (power - 1.0);

  if (!isfinite(extrapolation_work)) {
    return NUMERICAL_STATUS_NUMERICAL_FAILURE;
  }

  *extrapolation = extrapolation_work;

  return NUMERICAL_STATUS_SUCCESS;
}
