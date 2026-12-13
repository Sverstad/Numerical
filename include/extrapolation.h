#ifndef EXTRAPOLATION_H
#define EXTRAPOLATION_H

#include <stddef.h>

#include "numerical_status.h"



/**
 * @brief Computes a better estimate using Richardson extrapolation.
 *
 * @param d1            Estimate with error of order 2 and step size h/2.
 * @param d2            Estimate with error of order 2 and step size h.
 * @param extrapolation Pointer to a writable double where the calculated extrapolation is stored.
 *
 * @note The pointer extrapolation must reference a writable double.
 * @note The estimate d1 must be calculated using step size h/2.
 * @note The estimate d2 must be calculated using step size h.
 * @note Both estimates must have a leading error term proportional to h^2.
 * @note The calculated derivative is stored in extrapolation.
 * @note Outputs remain unchanged on failure.
 *
 * @return NUMERICAL_STATUS_SUCCESS on success.
 * @return NUMERICAL_STATUS_INVALID_ARGUMENT if an argument is invalid.
 * @return NUMERICAL_STATUS_NUMERICAL_FAILURE if the computed derivative
 *         is non-finite.
 */
numerical_status richardson(
  double d1,
  double d2,
  double *extrapolation
);



/**
 * @brief Computes a better estimate using Romberg's method.
 *
 * @param d1            Estimate with error of order 2 and step size h/2.
 * @param d2            Estimate with error of order 2 and step size h.
 * @param k             Exponent defining the leading error term h^(2*k).
 * @param extrapolation Pointer to a writable double where the calculated extrapolation is stored.
 *
 * @note The pointer extrapolation must reference a writable double.
 * @note The estimate d1 must be calculated using step size h/2.
 * @note The estimate d2 must be calculated using step size h.
 * @note Both estimates must have a leading error term proportional to h^(2*k).
 * @note The calculated extrapolation is stored in extrapolation.
 * @note Outputs remain unchanged on failure.
 *
 * @return NUMERICAL_STATUS_SUCCESS on success.
 * @return NUMERICAL_STATUS_INVALID_ARGUMENT if an argument is invalid.
 * @return NUMERICAL_STATUS_NUMERICAL_FAILURE if the computed extrapolation
 *         is non-finite.
 */
numerical_status romberg(
  double d1,
  double d2,
  unsigned k,
  double *extrapolation
);



#endif
