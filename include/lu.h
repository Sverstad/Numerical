#ifndef LU_H
#define LU_H

#include <stddef.h>

#include "numerical_status.h"


/**
 * @brief Computes the LU decomposition of an n by n matrix A.
 *
 * @param n    Dimensions of the A matrix.
 * @param A    An n by n matrix to be decomposed.
 * @param L    Output buffer for the lower triangular n by n matrix.
 * @param U    Output buffer for the upper triangular n by n matrix.
 * @param perm Output buffer for the permutation vector of n elements.
 *
 * @note The value n must be greater than zero.
 * @note The matrix A must have dimensions n by n.
 * @note The matrix L must have dimensions n by n.
 * @note The matrix U must have dimensions n by n.
 * @note The array perm must have length n.
 * @note The memory regions occupied by A, L, U and perm must not overlap.
 * @note The matrix U is an upper triangular n by n matrix.
 * @note The matrix L is a lower triangular n by n matrix.
 * @note The array perm is a permutation vector of length n.
 * @note Outputs remain unchanged on failure.
 *
 * @return NUMERICAL_STATUS_SUCCESS on success.
 * @return NUMERICAL_STATUS_INVALID_ARGUMENT if an argument is invalid.
 * @return NUMERICAL_STATUS_NONFINITE_ARGUMENT if an argument is non-finite.
 * @return NUMERICAL_STATUS_ALLOCATION_FAILED if allocation fails.
 * @return NUMERICAL_STATUS_NUMERICAL_FAILURE on numerical failure.
 */
numerical_status lu_decomposition(
  size_t n,
  const double (*A)[n],
  double (*L)[n],
  double (*U)[n],
  size_t *perm
);



/**
 * @brief Solves the linear system Ax = b using LU decomposition.
 *
 * @param n Dimensions of the A matrix.
 * @param A An n by n matrix.
 * @param b A vector of length n.
 * @param x Output buffer for the solution to the system.
 *
 * @note The value n must be greater than zero.
 * @note The matrix A must have dimensions n by n.
 * @note The vector b must have length n.
 * @note The array x must have length n.
 * @note The memory regions occupied by A and b must not overlap.
 * @note The memory regions occupied by A and x must not overlap.
 * @note The memory regions occupied by b and x may overlap.
 * @note The matrix A must be nonsingular for the system to have a unique solution.
 * @note The array x contains n elements on success.
 * @note The output x remains unchanged on failure.
 *
 * @return NUMERICAL_STATUS_SUCCESS on success.
 * @return NUMERICAL_STATUS_INVALID_ARGUMENT if an argument is invalid.
 * @return NUMERICAL_STATUS_NONFINITE_ARGUMENT if an argument is non-finite.
 * @return NUMERICAL_STATUS_ALLOCATION_FAILED if allocation fails.
 * @return NUMERICAL_STATUS_NUMERICAL_FAILURE on numerical failure.
 */
numerical_status lu_solver(
  size_t n,
  const double (*A)[n],
  const double *b,
  double *x
);



/**
 * @brief Computes the least squares solution for an n by m matrix A and
 *        an n-element vector b using normal equations and LU decomposition.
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
numerical_status lu_least_squares(
  size_t n,
  size_t m,
  const double (*A)[m],
  const double *b,
  double *x
);



#endif
