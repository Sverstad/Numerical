#ifndef DERIVATIVES_H
#define DERIVATIVES_H

#include <stddef.h>

#include "numerical_status.h"



/**
 * @brief Computes the first derivative using the three-point formula.
 *
 * @param f          Function to be differentiated. Must reference a valid
 *                    function that takes a double and returns a double.
 * @param x          Point at which the derivative is calculated.
 * @param h          Positive step size used in the finite difference
 *                    approximation.
 * @param derivative Pointer to a writable double where the calculated
 *                    derivative is stored.
 *
 * @note The step size h must be positive.
 * @note The function pointer f must reference a valid function.
 * @note The pointer derivative must reference a writable double.
 * @note The calculated derivative is stored in derivative.
 * @note Outputs remain unchanged on failure.
 *
 * @return NUMERICAL_STATUS_SUCCESS on success.
 * @return NUMERICAL_STATUS_INVALID_ARGUMENT if an argument is invalid.
 * @return NUMERICAL_STATUS_NUMERICAL_FAILURE if the computed derivative
 *         is non-finite.
 */
numerical_status three_point_first(
  double (*f)(double),
  double x,
  double h,
  double *derivative
);



/**
 * @brief Computes the second derivative using the three-point formula.
 *
 * @param f          Function to be differentiated. Must reference a valid
 *                    function that takes a double and returns a double.
 * @param x          Point at which the derivative is calculated.
 * @param h          Positive step size used in the finite difference
 *                    approximation.
 * @param derivative Pointer to a writable double where the calculated
 *                    derivative is stored.
 *
 * @note The step size h must be positive.
 * @note The function pointer f must reference a valid function.
 * @note The pointer derivative must reference a writable double.
 * @note The calculated derivative is stored in derivative.
 * @note Outputs remain unchanged on failure.
 *
 * @return NUMERICAL_STATUS_SUCCESS on success.
 * @return NUMERICAL_STATUS_INVALID_ARGUMENT if an argument is invalid.
 * @return NUMERICAL_STATUS_NUMERICAL_FAILURE if the computed derivative
 *         is non-finite.
 */
numerical_status three_point_second(
  double (*f)(double),
  double x,
  double h,
  double *derivative
);



#endif
