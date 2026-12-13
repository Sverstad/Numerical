#ifndef QUADRATURE_H
#define QUADRATURE_H

#include <stddef.h>

#include "numerical_status.h"



/**
 * @brief Computes the area under the curve using the composite trapezoidal rule.
 *
 * @param f    Function to be integrated. Must reference a valid function
 *             that takes a double and returns a double.
 * @param n    Number of subintervals.
 * @param a    Beginning of the interval.
 * @param b    End of the interval.
 * @param area Pointer to a writable double where the calculated integral is stored.
 *
 * @note The number of subintervals n must not be equal to zero.
 * @note The values a and b must be finite.
 * @note The function pointer f must reference a valid function that takes a double and returns a double.
 * @note The pointer area must reference a writable double.
 * @note The calculated integral is stored in area.
 *
 * @return NUMERICAL_STATUS_SUCCESS on success.
 * @return NUMERICAL_STATUS_INVALID_ARGUMENT if an argument is invalid.
 * @return NUMERICAL_STATUS_NUMERICAL_FAILURE if the computed area is non-finite.
 */
numerical_status trapez(
  double (*f)(double),
  size_t n,
  double a,
  double b,
  double *area
);



/**
 * @brief Computes the area under the curve using Simpson's 1/3 rule.
 *
 * @param f    Function to be integrated. Must reference a valid function
 *             that takes a double and returns a double.
 * @param n    Number of subintervals.
 * @param a    Beginning of the interval.
 * @param b    End of the interval.
 * @param area Pointer to a writable double where the calculated integral is stored.
 *
 * @note The number of subintervals n must not be equal to zero.
 * @note The number of subintervals n must be even.
 * @note The values a and b must be finite.
 * @note The function pointer f must reference a valid function that takes a double and returns a double.
 * @note The pointer area must reference a writable double.
 * @note The calculated integral is stored in area.
 *
 * @return NUMERICAL_STATUS_SUCCESS on success.
 * @return NUMERICAL_STATUS_INVALID_ARGUMENT if an argument is invalid.
 * @return NUMERICAL_STATUS_NUMERICAL_FAILURE if the computed area is non-finite.
 */
numerical_status simpsons(
  double (*f)(double),
  size_t n,
  double a,
  double b,
  double *area
);



#endif
