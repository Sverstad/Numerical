#include <stddef.h>
#include <stdint.h>

#include "numerical_status.h"
#include "numerical_validate.h"



/*
 * Function:  valid_args 
 * ---------------------
 * Helper function that validates args
*/
static inline bool valid_args(size_t n, size_t samples) {
  return samples >= 2 &&
  n != 0 &&
  safe_allocation_size(n, samples) &&
  safe_allocation_size(n * samples, sizeof(double));
}



/*
 * Function:  bernstein1D 
 * ----------------------
 * Bernstein bezier implemented in 1D
*/
static inline void bernstein1D(
  const double *x,
  const size_t i,
  const size_t samples,
  double *p
) {
  const double a = x[0];
  const double b = 3 * (x[1] - x[0]);
  const double c = 3 * (x[2] - x[1]) - b;
  const double d = x[3] - x[0] - b - c;

  size_t offset = samples * i;
  for (size_t j = 0; j < samples; j++) {
    const double t = j / (double)(samples - 1);
    const size_t k = offset + j;

    p[k] = a + t * (b + t * (c + t * d));
  }
}



/*
 * Function:  de_casteljau1D 
 * -------------------------
 * De Casteljau's algorithm implemented in 1D
*/
static inline void de_casteljau1D(
  const double *x,
  const size_t i,
  const size_t samples,
  double *p
) {
  size_t offset = samples * i;
  for (size_t j = 0; j < samples; j++) {
    const double t = j / (double)(samples - 1);
    const size_t k = offset + j;

    const double a = x[0] + (x[1] - x[0]) * t;
    const double b = x[1] + (x[2] - x[1]) * t;
    const double c = x[2] + (x[3] - x[2]) * t;

    const double d = a + (b - a) * t;
    const double e = b + (c - b) * t;

    p[k] = d + (e - d) * t;
  }
}




/*
 * Function:  bernstein
 * --------------------
 * Computes a cubic 2D Bezier curve using the Bernstein polynomial representation.
 *
 * Parameters:
 *   matrix:
 *     Control-point matrix. Each row contains four 2D control points in the following order:
 *       {x0, y0, x1, y1, x2, y2, x3, y3}
 *
 *   n:
 *     Number of segments for the Bezier curve. Must be greater than zero.
 *
 *   samples:
 *     Number of samples generated per segment. Must be at least two.
 *     Each segment is sampled independently.
 *     Samples are uniformly distributed over t in [0, 1] including endpoints.
 *     Adjacent segments sharing an endpoint produce duplicate samples at their shared boundary.
 *
 *   xp, yp:
 *     Output arrays of length n * samples.
 *     Each segment occupies a contiguous block of samples elements.
 *
 * Requirements:
 *   - matrix, xp and yp must reference valid memory regions of sufficient size.
 *   - matrix must reference an array of n rows, and each row of length 8.
 *   - xp and yp must reference arrays of n * samples elements.
 *   - The memory regions occupied by matrix, xp and yp must not overlap.
 *
 * Outputs:
 *   xp contains the sampled X coordinates.
 *   yp contains the sampled Y coordinates.
 *
 *   Outputs remain unchanged on failure.
 *
 * Returns:
 *   NUMERICAL_STATUS_SUCCESS on success.
 *   NUMERICAL_STATUS_INVALID_ARGUMENT if an argument is invalid.
 */
numerical_status bernstein(
  const double (*matrix)[8],
  const size_t n,
  const size_t samples,
  double *xp,
  double *yp
) {
  if (!all_nonnull(3, matrix, xp, yp))
    return NUMERICAL_STATUS_INVALID_ARGUMENT;

  if (!valid_args(n, samples))
    return NUMERICAL_STATUS_INVALID_ARGUMENT;

  for (size_t i = 0; i < n; i++) {
    const double x[] = {matrix[i][0], matrix[i][2], matrix[i][4], matrix[i][6]};
    const double y[] = {matrix[i][1], matrix[i][3], matrix[i][5], matrix[i][7]};

    bernstein1D(x, i, samples, xp);
    bernstein1D(y, i, samples, yp);
  }

  return NUMERICAL_STATUS_SUCCESS;
}



/*
 * Function:  space_bernstein
 * --------------------------
 * Computes a 3D cubic Bezier space curve using the Bernstein polynomial representation.
 *
 * Parameters:
 *   matrix:
 *     Control-point matrix. Each row contains four 3D control points in the following order:
 *       {x0, y0, z0, x1, y1, z1, x2, y2, z2, x3, y3, z3}
 *
 *   n:
 *     Number of segments for the Bezier curve. Must be greater than zero.
 *
 *   samples:
 *     Number of samples generated per segment. Must be at least two.
 *     Each segment is sampled independently.
 *     Samples are uniformly distributed over t in [0, 1] including endpoints.
 *     Adjacent segments sharing an endpoint produce duplicate samples at their shared boundary.
 *
 *   xp, yp, zp:
 *     Output arrays of length n * samples.
 *     Each segment occupies a contiguous block of samples elements.
 *
 * Requirements:
 *   - matrix, xp, yp and zp must reference valid memory regions of sufficient size.
 *   - matrix must reference an array of n rows, and each row of length 12.
 *   - xp, yp and zp must reference arrays of n * samples elements.
 *   - The memory regions occupied by matrix, xp, yp and zp must not overlap.
 *
 * Outputs:
 *   xp contains the sampled X coordinates.
 *   yp contains the sampled Y coordinates.
 *   zp contains the sampled Z coordinates.
 *
 *   Outputs remain unchanged on failure.
 *
 * Returns:
 *   NUMERICAL_STATUS_SUCCESS on success.
 *   NUMERICAL_STATUS_INVALID_ARGUMENT if an argument is invalid.
 */
numerical_status space_bernstein(
  const double (*matrix)[12],
  const size_t n,
  const size_t samples,
  double *xp,
  double *yp,
  double *zp
) {
  if (!all_nonnull(4, matrix, xp, yp, zp))
    return NUMERICAL_STATUS_INVALID_ARGUMENT;

  if (!valid_args(n, samples))
    return NUMERICAL_STATUS_INVALID_ARGUMENT;

  for (size_t i = 0; i < n; i++) {
    const double x[] = {matrix[i][0], matrix[i][3], matrix[i][6], matrix[i][9]};
    const double y[] = {matrix[i][1], matrix[i][4], matrix[i][7], matrix[i][10]};
    const double z[] = {matrix[i][2], matrix[i][5], matrix[i][8], matrix[i][11]};

    bernstein1D(x, i, samples, xp);
    bernstein1D(y, i, samples, yp);
    bernstein1D(z, i, samples, zp);
  }

  return NUMERICAL_STATUS_SUCCESS;
}



/*
 * Function:  de_casteljau
 * -----------------------
 * Computes a cubic 2D Bezier curve using De Casteljau's algorithm.
 *
 * Parameters:
 *   matrix:
 *     Control-point matrix. Each row contains four 2D control points in the following order:
 *       {x0, y0, x1, y1, x2, y2, x3, y3}
 *
 *   n:
 *     Number of segments for the Bezier curve. Must be greater than zero.
 *
 *   samples:
 *     Number of samples generated per segment. Must be at least two.
 *     Each segment is sampled independently.
 *     Samples are uniformly distributed over t in [0, 1] including endpoints.
 *     Adjacent segments sharing an endpoint produce duplicate samples at their shared boundary.
 *
 *   xp, yp:
 *     Output arrays of length n * samples.
 *     Each segment occupies a contiguous block of samples elements.
 *
 * Requirements:
 *   - matrix, xp and yp must reference valid memory regions of sufficient size.
 *   - matrix must reference an array of n rows, and each row of length 8.
 *   - xp and yp must reference arrays of n * samples elements.
 *   - The memory regions occupied by matrix, xp and yp must not overlap.
 *
 * Outputs:
 *   xp contains the sampled X coordinates.
 *   yp contains the sampled Y coordinates.
 *
 *   Outputs remain unchanged on failure.
 *
 * Returns:
 *   NUMERICAL_STATUS_SUCCESS on success.
 *   NUMERICAL_STATUS_INVALID_ARGUMENT if an argument is invalid.
 */
numerical_status de_casteljau(
  const double (*matrix)[8],
  const size_t n,
  const size_t samples,
  double *xp,
  double *yp
) {
  if (!all_nonnull(3, matrix, xp, yp))
    return NUMERICAL_STATUS_INVALID_ARGUMENT;

  if (!valid_args(n, samples))
    return NUMERICAL_STATUS_INVALID_ARGUMENT;

  for (size_t i = 0; i < n; i++) {
    const double x[] = {matrix[i][0], matrix[i][2], matrix[i][4], matrix[i][6]};
    const double y[] = {matrix[i][1], matrix[i][3], matrix[i][5], matrix[i][7]};

    de_casteljau1D(x, i, samples, xp);
    de_casteljau1D(y, i, samples, yp);
  }

  return NUMERICAL_STATUS_SUCCESS;
}



/*
 * Function:  space_de_casteljau
 * -----------------------------
 * Computes a 3D cubic Bezier space curve using De Casteljau's algorithm.
 *
 * Parameters:
 *   matrix:
 *     Control-point matrix. Each row contains four 3D control points in the following order:
 *       {x0, y0, z0, x1, y1, z1, x2, y2, z2, x3, y3, z3}
 *
 *   n:
 *     Number of segments for the Bezier curve. Must be greater than zero.
 *
 *   samples:
 *     Number of samples generated per segment. Must be at least two.
 *     Each segment is sampled independently.
 *     Samples are uniformly distributed over t in [0, 1] including endpoints.
 *     Adjacent segments sharing an endpoint produce duplicate samples at their shared boundary.
 *
 *   xp, yp, zp:
 *     Output arrays of length n * samples.
 *     Each segment occupies a contiguous block of samples elements.
 *
 * Requirements:
 *   - matrix, xp, yp and zp must reference valid memory regions of sufficient size.
 *   - matrix must reference an array of n rows, and each row of length 12.
 *   - xp, yp and zp must reference arrays of n * samples elements.
 *   - The memory regions occupied by matrix, xp, yp and zp must not overlap.
 *
 * Outputs:
 *   xp contains the sampled X coordinates.
 *   yp contains the sampled Y coordinates.
 *   zp contains the sampled Z coordinates.
 *
 *   Outputs remain unchanged on failure.
 *
 * Returns:
 *   NUMERICAL_STATUS_SUCCESS on success.
 *   NUMERICAL_STATUS_INVALID_ARGUMENT if an argument is invalid.
 */
numerical_status space_de_casteljau(
  const double (*matrix)[12],
  const size_t n,
  const size_t samples,
  double *xp,
  double *yp,
  double *zp
) {
  if (!all_nonnull(4, matrix, xp, yp, zp))
    return NUMERICAL_STATUS_INVALID_ARGUMENT;
  
  if (!valid_args(n, samples))
    return NUMERICAL_STATUS_INVALID_ARGUMENT;
  
  for (size_t i = 0; i < n; i++) {
    const double x[] = {matrix[i][0], matrix[i][3], matrix[i][6], matrix[i][9]};
    const double y[] = {matrix[i][1], matrix[i][4], matrix[i][7], matrix[i][10]};
    const double z[] = {matrix[i][2], matrix[i][5], matrix[i][8], matrix[i][11]};

    de_casteljau1D(x, i, samples, xp);
    de_casteljau1D(y, i, samples, yp);
    de_casteljau1D(z, i, samples, zp);
  }

  return NUMERICAL_STATUS_SUCCESS;
}
