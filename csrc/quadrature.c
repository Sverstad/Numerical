#include <stddef.h>
#include <stdint.h>
#include <math.h>

#include "numerical_status.h"
#include "numerical_validate.h"



/*
 * Function:  trapez
 * -----------------
 * Computes the area under the curve using composite trapezoidal rule.
 *
 * Parameters:
 *   f:
 *     Function to be integrated.
 * 
 *   n:
 *     Number of subintervals.
 * 
 *   a:
 *     Beginning of the interval.
 * 
 *   b:
 *     End of the interval.
 *
 *   area:
 *     Pointer to a writable double where the calculated integral is stored.
 *
 * Requirements:
 *   - n is not equal to 0.
 *   - a and b are finite.
 *   - f references a valid function that takes a double and returns a double.
 *   - area references a writable double.
 *
 * Outputs:
 *   area contains the calculated integral
 *
 * Returns:
 *   NUMERICAL_STATUS_SUCCESS on success.
 *   NUMERICAL_STATUS_INVALID_ARGUMENT if an argument is invalid.
 *   NUMERICAL_STATUS_NUMERICAL_FAILURE if the computed area is non-finite.
 */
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



/*
 * Function:  simpsons
 * -------------------
 * Computes the area under the curve using Simpson's 1/3 rule.
 *
 * Parameters:
 *   f:
 *     Function to be integrated.
 * 
 *   n:
 *     Number of subintervals.
 * 
 *   a:
 *     Beginning of the interval.
 * 
 *   b:
 *     End of the interval.
 *
 *   area:
 *     Pointer to a writable double where the calculated integral is stored.
 *
 * Requirements:
 *   - n is not equal to 0.
 *   - n must be even.
 *   - a and b are finite.
 *   - f references a valid function that takes a double and returns a double.
 *   - area references a writable double.
 *
 * Outputs:
 *   area contains the calculated integral
 *
 * Returns:
 *   NUMERICAL_STATUS_SUCCESS on success.
 *   NUMERICAL_STATUS_INVALID_ARGUMENT if an argument is invalid.
 *   NUMERICAL_STATUS_NUMERICAL_FAILURE if the computed area is non-finite.
 */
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
