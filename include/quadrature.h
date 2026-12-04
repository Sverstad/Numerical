#ifndef QUADRATURE_H
#define QUADRATURE_H

#include <stddef.h>

#include "numerical_status.h"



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
numerical_status trapez(
  double (*f)(double),
  size_t n,
  double a,
  double b,
  double *area
);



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
numerical_status simpsons(
  double (*f)(double),
  size_t n,
  double a,
  double b,
  double *area
);



#endif
