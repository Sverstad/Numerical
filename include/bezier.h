#ifndef BEZIER_H
#define BEZIER_H

#include <stddef.h>

#include "numerical_status.h"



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
);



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
);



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
);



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
);



#endif
