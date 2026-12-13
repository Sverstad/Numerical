#ifndef SVD_H
#define SVD_H

#include <stddef.h>

#include "numerical_status.h"



/**
 * @brief Computes the SVD of an n by m matrix A.
 *
 * @param n         Dimensions of the A matrix.
 * @param m         Dimensions of the A matrix.
 * @param r         The smallest dimension of the A matrix.
 * @param A         An n by m matrix to be decomposed.
 * @param U         An n by r matrix.
 * @param sigma     A vector of r elements.
 * @param V         An m by r matrix.
 * @param max_sweeps Maximum number of sweeps.
 *
 * @note The value n must be greater than zero.
 * @note The value m must be greater than zero.
 * @note The value r must equal min(n, m).
 * @note The value max_sweeps must be positive.
 * @note The matrix A must have dimensions n by m.
 * @note The matrix U must have dimensions n by r.
 * @note The matrix V must have dimensions m by r.
 * @note The vector sigma must contain r elements.
 * @note The memory regions occupied by A, U, sigma and V must not overlap.
 * @note The output matrix U has dimensions n by r.
 * @note The output vector sigma contains r elements.
 * @note The output matrix V has dimensions m by r.
 * @note Outputs remain unchanged on failure.
 *
 * @return NUMERICAL_STATUS_SUCCESS on success.
 * @return NUMERICAL_STATUS_INVALID_ARGUMENT if an argument is invalid.
 * @return NUMERICAL_STATUS_NONFINITE_ARGUMENT if an argument is non-finite.
 * @return NUMERICAL_STATUS_ALLOCATION_FAILED if allocation fails.
 * @return NUMERICAL_STATUS_NUMERICAL_FAILURE on numerical failure.
 */
numerical_status sv_decomposition(
  size_t n,
  size_t m,
  size_t r,
  const double (*A)[m],
  double (*U)[r],
  double *sigma,
  double (*V)[r],
  unsigned max_sweeps
);



/**
 * @brief Computes the least squares solution for an n by m matrix A and
 *        an n-element vector b using SVD.
 *
 * @param n Dimensions of the A matrix.
 * @param m Dimensions of the A matrix.
 * @param A An n by m matrix.
 * @param b A vector of length n.
 * @param x Output buffer for the solution to the system.
 *
 * @note The value n must be greater than or equal to m.
 * @note The value m must be greater than zero.
 * @note The matrix A must have dimensions n by m.
 * @note The vector b must have length n.
 * @note The array x must have length m.
 * @note The memory regions occupied by A and b must not overlap.
 * @note The memory regions occupied by A and x must not overlap.
 * @note The memory regions occupied by b and x may overlap.
 * @note The array x contains m elements on success.
 * @note The output x remains unchanged on failure.
 *
 * @return NUMERICAL_STATUS_SUCCESS on success.
 * @return NUMERICAL_STATUS_INVALID_ARGUMENT if an argument is invalid.
 * @return NUMERICAL_STATUS_NONFINITE_ARGUMENT if an argument is non-finite.
 * @return NUMERICAL_STATUS_ALLOCATION_FAILED if allocation fails.
 * @return NUMERICAL_STATUS_NUMERICAL_FAILURE on numerical failure.
 */
numerical_status sv_least_squares(
  size_t n,
  size_t m,
  const double (*A)[m],
  const double *b,
  double *x
);



#endif
