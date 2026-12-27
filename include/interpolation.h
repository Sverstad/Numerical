#ifndef INTERPOLATION_H
#define INTERPOLATION_H

#include <stddef.h>

#include "numerical_status.h"



/**
 * @brief Computes an interpolating polynomial of the provided points using Lagrange form.
 *
 * @param n       Number of points to be interpolated.
 * @param x       X coordinates of the points to be interpolated.
 * @param y       Y coordinates of the points to be interpolated.
 * @param samples Number of samples generated. Must be at least two.
 * @param p       Output array of length samples for the interpolated Y coordinates.
 *
 * @note Samples are uniformly distributed between the endpoints.
 * @note The output samples are uniformly distributed over [x[0], x[n-1]].
 * @note The pointers x, y and p must reference valid memory regions of sufficient size.
 * @note All elements of x and y must be finite.
 * @note The memory regions occupied by x, y and p must not overlap.
 * @note The number of points n must be greater than zero.
 * @note The elements of x must be distinct.
 * @note The elements of x must be in strictly increasing order.
 * @note The arrays x and y must contain at least n elements.
 * @note The array p must contain at least samples elements.
 *
 * @return NUMERICAL_STATUS_SUCCESS on success.
 * @return NUMERICAL_STATUS_INVALID_ARGUMENT if an argument is invalid.
 * @return NUMERICAL_STATUS_NUMERICAL_FAILURE if a computed interpolation value is non-finite.
 * @return NUMERICAL_STATUS_ALLOCATION_FAILED if allocation fails.
 */
numerical_status lagrange(
  size_t n,
  const double *x,
  const double *y,
  size_t samples,
  double *p
);



/**
 * @brief Computes an interpolating polynomial of the provided points using Newton's divided differences.
 *
 * @param n       Number of points to be interpolated.
 * @param x       X coordinates of the points to be interpolated.
 * @param y       Y coordinates of the points to be interpolated.
 * @param samples Number of samples generated. Must be at least two.
 * @param p       Output array of length samples for the interpolated
 *                Y coordinates.
 *
 * @note Samples are uniformly distributed between the endpoints.
 * @note The output samples are uniformly distributed over [x[0], x[n-1]].
 * @note The pointers x, y and p must reference valid memory regions of sufficient size.
 * @note All elements of x and y must be finite.
 * @note The memory regions occupied by x, y and p must not overlap.
 * @note The number of points n must be greater than zero.
 * @note The elements of x must be distinct.
 * @note The elements of x must be in strictly increasing order.
 * @note The arrays x and y must contain at least n elements.
 * @note The array p must contain at least samples elements.
 *
 * @return NUMERICAL_STATUS_SUCCESS on success.
 * @return NUMERICAL_STATUS_INVALID_ARGUMENT if an argument is invalid.
 * @return NUMERICAL_STATUS_NUMERICAL_FAILURE if a computed interpolation value is non-finite.
 * @return NUMERICAL_STATUS_ALLOCATION_FAILED if allocation fails.
 */
numerical_status newton(
  size_t n,
  const double *x,
  const double *y,
  size_t samples,
  double *p
);



/**
 * @brief Computes n Chebyshev nodes on the interval [start, end].
 *
 * @param start Start of the interval.
 * @param end   End of the interval.
 * @param n     Number of nodes to be calculated.
 * @param nodes Output array of length n containing the calculated Chebyshev nodes.
 *
 * @note The values start and end must be finite.
 * @note The value start must be strictly less than end.
 * @note The number of nodes n must be greater than zero.
 * @note The pointer nodes must reference a valid memory region containing at least n doubles.
 * @note The generated nodes are ordered in ascending order.
 * @note The nodes are located strictly inside the interval (start, end), not at its endpoints.
 *
 * @return NUMERICAL_STATUS_SUCCESS on success.
 * @return NUMERICAL_STATUS_INVALID_ARGUMENT if an argument is invalid.
 */
numerical_status chebyshev_nodes(
  double start,
  double end,
  size_t n,
  double *nodes
);



#endif
