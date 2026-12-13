#ifndef BEZIER_H
#define BEZIER_H

#include <stddef.h>

#include "numerical_status.h"



/**
 * @brief Computes a cubic 2D Bezier curve using the Bernstein polynomial.
 *
 * Each segment is sampled independently over the interval [0, 1].
 * Adjacent segments sharing an endpoint produce duplicate samples.
 *
 * @param matrix  Control-point matrix containing n rows of 8 elements:
 *                {x0, y0, x1, y1, x2, y2, x3, y3}.
 * @param n       Number of Bezier segments. Must be greater than zero.
 * @param samples Number of samples per segment. Must be at least two.
 * @param xp      Output array of length n * samples for X coordinates.
 * @param yp      Output array of length n * samples for Y coordinates.
 *
 * @note Samples are uniformly distributed over [0, 1], including endpoints.
 * @note Each segment occupies a contiguous block of samples elements.
 * @note The memory regions occupied by the input and output arrays must not
 *       overlap.
 * @note All pointers must reference valid memory regions of sufficient size.
 * @note Outputs remain unchanged on failure.
 *
 * @return NUMERICAL_STATUS_SUCCESS on success.
 * @return NUMERICAL_STATUS_INVALID_ARGUMENT if an argument is invalid.
 */
numerical_status bernstein(
  const double (*matrix)[8],
  const size_t n,
  const size_t samples,
  double *xp,
  double *yp
);



/**
 * @brief Computes a cubic 3D Bezier curve using the Bernstein polynomial.
 *
 * Each segment is sampled independently over the interval [0, 1].
 * Adjacent segments sharing an endpoint produce duplicate samples.
 *
 * @param matrix  Control-point matrix containing n rows of 12 elements:
 *                {x0, y0, z0, x1, y1, z1, x2, y2, z2, x3, y3, z3}.
 * @param n       Number of Bezier segments. Must be greater than zero.
 * @param samples Number of samples per segment. Must be at least two.
 * @param xp      Output array of length n * samples for X coordinates.
 * @param yp      Output array of length n * samples for Y coordinates.
 * @param zp      Output array of length n * samples for Z coordinates.
 *
 * @note Samples are uniformly distributed over [0, 1], including endpoints.
 * @note Each segment occupies a contiguous block of samples elements.
 * @note The memory regions occupied by the input and output arrays must not
 *       overlap.
 * @note All pointers must reference valid memory regions of sufficient size.
 * @note Outputs remain unchanged on failure.
 *
 * @return NUMERICAL_STATUS_SUCCESS on success.
 * @return NUMERICAL_STATUS_INVALID_ARGUMENT if an argument is invalid.
 */
numerical_status space_bernstein(
  const double (*matrix)[12],
  const size_t n,
  const size_t samples,
  double *xp,
  double *yp,
  double *zp
);



/**
 * @brief Computes a cubic 2D Bezier curve using De Casteljau's algorithm.
 *
 * Each segment is sampled independently over the interval [0, 1].
 * Adjacent segments sharing an endpoint produce duplicate samples.
 *
 * @param matrix  Control-point matrix containing n rows of 8 elements:
 *                {x0, y0, x1, y1, x2, y2, x3, y3}.
 * @param n       Number of Bezier segments. Must be greater than zero.
 * @param samples Number of samples per segment. Must be at least two.
 * @param xp      Output array of length n * samples for X coordinates.
 * @param yp      Output array of length n * samples for Y coordinates.
 *
 * @note Samples are uniformly distributed over [0, 1], including endpoints.
 * @note Each segment occupies a contiguous block of samples elements.
 * @note The memory regions occupied by the input and output arrays must not
 *       overlap.
 * @note All pointers must reference valid memory regions of sufficient size.
 * @note Outputs remain unchanged on failure.
 *
 * @return NUMERICAL_STATUS_SUCCESS on success.
 * @return NUMERICAL_STATUS_INVALID_ARGUMENT if an argument is invalid.
 */
numerical_status de_casteljau(
  const double (*matrix)[8],
  const size_t n,
  const size_t samples,
  double *xp,
  double *yp
);



/**
 * @brief Computes a cubic 3D Bezier curve using De Casteljau's algorithm.
 *
 * Each segment is sampled independently over the interval [0, 1].
 * Adjacent segments sharing an endpoint produce duplicate samples.
 *
 * @param matrix  Control-point matrix containing n rows of 12 elements:
 *                {x0, y0, z0, x1, y1, z1, x2, y2, z2, x3, y3, z3}.
 * @param n       Number of Bezier segments. Must be greater than zero.
 * @param samples Number of samples per segment. Must be at least two.
 * @param xp      Output array of length n * samples for X coordinates.
 * @param yp      Output array of length n * samples for Y coordinates.
 * @param zp      Output array of length n * samples for Z coordinates.
 *
 * @note Samples are uniformly distributed over [0, 1], including endpoints.
 * @note Each segment occupies a contiguous block of samples elements.
 * @note The memory regions occupied by the input and output arrays must not
 *       overlap.
 * @note All pointers must reference valid memory regions of sufficient size.
 * @note Outputs remain unchanged on failure.
 *
 * @return NUMERICAL_STATUS_SUCCESS on success.
 * @return NUMERICAL_STATUS_INVALID_ARGUMENT if an argument is invalid.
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
