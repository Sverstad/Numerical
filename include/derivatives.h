#ifndef DERIVATIVES_H
#define DERIVATIVES_H

#include <stddef.h>

#include "numerical_status.h"



/*
 * Function:  three_point_first
 * ----------------------------
 * Computes the derivative using the three point formula.
 *
 * Parameters:
 *   f:
 *     Function to be differentiated.
 * 
 *   x:
 *     Point to find the derivative.
 * 
 *   h:
 *     Positive step size used in the finite difference approximation.
 *
 *   derivative:
 *     Pointer to a writable double where the calculated derivative is stored.
 *
 * Requirements:
 *   - h is positive.
 *   - f references a valid function that takes a double and returns a double.
 *   - derivative references a writable double.
 *
 * Outputs:
 *   derivative contains the calculated derivative.
 * 
 *   Outputs remain unchanged on failure.
 *
 * Returns:
 *   NUMERICAL_STATUS_SUCCESS on success.
 *   NUMERICAL_STATUS_INVALID_ARGUMENT if an argument is invalid.
 *   NUMERICAL_STATUS_NUMERICAL_FAILURE if the computed derivative is non-finite.
 */
numerical_status three_point_first(
  double (*f)(double),
  double x,
  double h,
  double *derivative
);



/*
 * Function:  three_point_second
 * ----------------------------
 * Computes the second derivative using the three point formula.
 *
 * Parameters:
 *   f:
 *     Function to be differentiated.
 * 
 *   x:
 *     Point to find the derivative.
 * 
 *   h:
 *     Positive step size used in the finite difference approximation.
 *
 *   derivative:
 *     Pointer to a writable double where the calculated derivative is stored.
 *
 * Requirements:
 *   - h is positive.
 *   - f references a valid function that takes a double and returns a double.
 *   - derivative references a writable double.
 *
 * Outputs:
 *   derivative contains the calculated derivative.
 * 
 *   Outputs remain unchanged on failure.
 *
 * Returns:
 *   NUMERICAL_STATUS_SUCCESS on success.
 *   NUMERICAL_STATUS_INVALID_ARGUMENT if an argument is invalid.
 *   NUMERICAL_STATUS_NUMERICAL_FAILURE if the computed derivative is non-finite.
 */
numerical_status three_point_second(
  double (*f)(double),
  double x,
  double h,
  double *derivative
);



#endif
