#include <stddef.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>

#include "numerical_status.h"
#include "numerical_validate.h"

#define PI 3.14159265358979323846



/*
 * Function:  lagrange_basis 
 * -------------------------
 * Calculates the value of l_i at t
*/
static inline double lagrange_basis(size_t n, const double *x, size_t i, double t) {
  double return_value = 1;
  for (size_t j = 0; j < n; j++) {
    if (j == i)
      continue;
    
    return_value *= (t - x[j]) / (x[i] - x[j]);
  }

  return return_value;
}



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
numerical_status lagrange(size_t n, const double *x, const double *y, size_t samples, double *p) {
  if (!all_nonnull(3, x, y, p) || n == 0 || samples < 2)
    return NUMERICAL_STATUS_INVALID_ARGUMENT;

  double dt = (x[n-1] - x[0]) / (samples - 1);

  for (size_t j = 0; j < samples; j++) {
    p[j] = 0;
    double t = x[0] + (double)j * dt;
    
    for (size_t i = 0; i < n; i++) {
      p[j] += y[i] * lagrange_basis(n, x, i, t);
    }
    if (!isfinite(p[j]))
      return NUMERICAL_STATUS_NUMERICAL_FAILURE;
  }

  return NUMERICAL_STATUS_SUCCESS;
}



/*
 * Function:  divided_differences 
 * ------------------------------
 * Calculates newtons divided differences
*/
static inline void divided_differences(size_t n, const double *x, const double *y, double *coef) {
  for (size_t i = 0; i < n; i++) {
    coef[i] = y[i];
  }

  for (size_t j = 1; j < n; j++) {
    for (size_t i = n - 1; i >= j; i--) {
      coef[i] = (coef[i] - coef[i - 1]) / (x[i] - x[i - j]);
    }
  }
}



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
numerical_status newton(size_t n, const double *x, const double *y, size_t samples, double *p) {
  numerical_status result = NUMERICAL_STATUS_INTERNAL_ERROR;
  double *coef = NULL;

  if (!all_nonnull(3, x, y, p) || n == 0 || samples < 2)
    return NUMERICAL_STATUS_INVALID_ARGUMENT;

  if (!safe_allocation_size(n, sizeof *coef)) {
    result = NUMERICAL_STATUS_ALLOCATION_FAILED;
    goto cleanup;
  }

  coef = malloc(n * sizeof *coef);
  
  if (coef == NULL) {
    result = NUMERICAL_STATUS_ALLOCATION_FAILED;
    goto cleanup;
  }

  divided_differences(n, x, y, coef);

  double dt = (x[n-1] - x[0]) / (samples - 1);

  for (size_t j = 0; j < samples; j++) {
    double t = x[0] + (double)j * dt;

    p[j] = coef[n - 1];

    for (size_t i = n - 1; i-- > 0;) {
      p[j] = coef[i] + (t - x[i]) * p[j];
    }

    if (!isfinite(p[j])) {
      result = NUMERICAL_STATUS_NUMERICAL_FAILURE;
      goto cleanup;
    }
  }

  result = NUMERICAL_STATUS_SUCCESS;

cleanup:
  free(coef);

  return result;
}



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
numerical_status chebyshev_nodes(double start, double end, size_t n, double *nodes) {
  if (nodes == NULL || !isfinite(start) || !isfinite(end) || end <= start || n == 0)
    return NUMERICAL_STATUS_INVALID_ARGUMENT;

  for (size_t i = 0; i < n; i++) {
    nodes[i] = cos((2.0 * (double)(n - i) - 1.0)*PI / (2.0 * (double)n));
    nodes[i] = (start * 0.5 + end * 0.5) + (end * 0.5 - start * 0.5)*nodes[i];
  }

  return NUMERICAL_STATUS_SUCCESS;
}
