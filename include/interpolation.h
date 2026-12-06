#ifndef INTERPOLATION_H
#define INTERPOLATION_H

#include <stddef.h>

#include "numerical_status.h"



/*
 * Function:  lagrange
 * -------------------
 * Computes an interpolating polynomial of the points provided using Lagrange form.
 *
 * Parameters:
 *   n:
 *     Number of points to be interpolated.
 * 
 *   x:
 *     x coordinates of the points to be interpolated.
 * 
 *   y:
 *     y coordinates of the points to be interpolated.
 *
 *   samples:
 *     Number of samples generated per segment. Must be at least two.
 *     Samples are uniformly distributed between the endpoints.
 *
 *   p:
 *     Output array of length samples.
 *
 * Requirements:
 *   - x, y and p must reference valid memory regions of sufficient size.
 *   - all elements of x and y must be finite.
 *   - The memory regions occupied by x, y and p must not overlap.
 *   - n must be greater than zero.
 *   - The elements of x must be distinct.
 *   - The elements of x must be in strictly increasing order.
 *   - x and y must contain at least n elements.
 *   - p must contain at least samples elements.
 *
 * Outputs:
 *   p contains the interpolated Y coordinates.
 *   The output samples are uniformly distributed over [x[0], x[n-1]].
 *
 * Returns:
 *   NUMERICAL_STATUS_SUCCESS on success.
 *   NUMERICAL_STATUS_INVALID_ARGUMENT if an argument is invalid.
 *   NUMERICAL_STATUS_NUMERICAL_FAILURE if a computed interpolation value is non-finite.
 */
numerical_status lagrange(
  size_t n,
  const double *x,
  const double *y,
  size_t samples,
  double *p
);



/*
 * Function:  newton
 * -----------------
 * Computes an interpolating polynomial of the points provided using Newton's divided differences.
 *
 * Parameters:
 *   n:
 *     Number of points to be interpolated.
 * 
 *   x:
 *     x coordinates of the points to be interpolated.
 * 
 *   y:
 *     y coordinates of the points to be interpolated.
 *
 *   samples:
 *     Number of samples generated per segment. Must be at least two.
 *     Samples are uniformly distributed between the endpoints.
 *
 *   p:
 *     Output array of length samples.
 *
 * Requirements:
 *   - x, y and p must reference valid memory regions of sufficient size.
 *   - all elements of x and y must be finite.
 *   - The memory regions occupied by x, y and p must not overlap.
 *   - n must be greater than zero.
 *   - The elements of x must be distinct.
 *   - The elements of x must be in strictly increasing order.
 *   - x and y must contain at least n elements.
 *   - p must contain at least samples elements.
 *
 * Outputs:
 *   p contains the interpolated Y coordinates.
 *   The output samples are uniformly distributed over [x[0], x[n-1]].
 *
 * Returns:
 *   NUMERICAL_STATUS_SUCCESS on success.
 *   NUMERICAL_STATUS_INVALID_ARGUMENT if an argument is invalid.
 *   NUMERICAL_STATUS_NUMERICAL_FAILURE if a computed interpolation value is non-finite.
 *   NUMERICAL_STATUS_ALLOCATION_FAILED if allocation fails.
 */
numerical_status newton(
  size_t n,
  const double *x,
  const double *y,
  size_t samples,
  double *p
);



/*
 * Function:  chebyshev_nodes
 * --------------------------
 * Computes n Chebyshev nodes on the interval [start, end].
 *
 * Parameters:
 *   n:
 *     Number of nodes to be calculated.
 * 
 *   start:
 *     start of the interval.
 * 
 *   end:
 *     end of the interval.
 *
 *   nodes:
 *     Output array of length n.
 *
 * Requirements:
 *   - start and end must be finite.
 *   - start must be strictly less than end.
 *   - n must be greater than zero.
 *   - nodes must reference a valid memory region containing at least n doubles.
 *
 * Outputs:
 *   nodes contains the calculated Chebyshev nodes.
 *   The generated nodes are ordered in ascending order.
 *   The nodes are located strictly inside the interval (start, end), not at its endpoints.
 *
 * Returns:
 *   NUMERICAL_STATUS_SUCCESS on success.
 *   NUMERICAL_STATUS_INVALID_ARGUMENT if an argument is invalid.
 */
numerical_status chebyshev_nodes(
  double start,
  double end,
  size_t n,
  double *nodes
);



#endif
