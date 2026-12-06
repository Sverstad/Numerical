#ifndef EXTRAPOLATION_H
#define EXTRAPOLATION_H

#include <stddef.h>

#include "numerical_status.h"



/*
 * Function:  richardson
 * ---------------------
 * Computes a better estimate using Richardson extrapolation.
 *
 * Parameters:
 *   d1:
 *     Estimate with error of order 2 and step size h/2.
 * 
 *   d2:
 *     Estimate with error of order 2 and step size h.
 *
 *   extrapolation:
 *     Pointer to a writable double where the calculated extrapolation is stored.
 *
 * Requirements:
 *   - extrapolation references a writable double.
 *   - d1 is calculated using step size h/2.
 *   - d2 is calculated using step size h.
 *   - Both estimates have a leading error term proportional to h^2.
 *
 * Outputs:
 *   extrapolation contains the calculated derivative.
 * 
 *   Outputs remain unchanged on failure.
 *
 * Returns:
 *   NUMERICAL_STATUS_SUCCESS on success.
 *   NUMERICAL_STATUS_INVALID_ARGUMENT if an argument is invalid.
 *   NUMERICAL_STATUS_NUMERICAL_FAILURE if the computed derivative is non-finite.
 */
numerical_status richardson(
  double d1,
  double d2,
  double *extrapolation
);



/*
 * Function:  romberg
 * ------------------
 * Computes a better estimate using Romberg's method.
 *
 * Parameters:
 *   d1:
 *     Estimate with error of order 2 and step size h/2.
 * 
 *   d2:
 *     Estimate with error of order 2 and step size h.
 * 
 *   k:
 *     Exponent defining the leading error term h^(2*k).
 *
 *   extrapolation:
 *     Pointer to a writable double where the calculated extrapolation is stored.
 *
 * Requirements:
 *   - extrapolation references a writable double.
 *   - d1 is calculated using step size h/2.
 *   - d2 is calculated using step size h.
 *   - Both estimates have a leading error term proportional to h^(2*k).
 *
 * Outputs:
 *   extrapolation contains the calculated derivative.
 * 
 *   Outputs remain unchanged on failure.
 *
 * Returns:
 *   NUMERICAL_STATUS_SUCCESS on success.
 *   NUMERICAL_STATUS_INVALID_ARGUMENT if an argument is invalid.
 *   NUMERICAL_STATUS_NUMERICAL_FAILURE if the computed derivative is non-finite.
 */
numerical_status romberg(
  double d1,
  double d2,
  unsigned k,
  double *extrapolation
);



#endif
