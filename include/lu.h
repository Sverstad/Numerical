#ifndef LU_H
#define LU_H

#include <stddef.h>

#include "numerical_status.h"



/*
 * Function:  lu_decomposition 
 * ---------------------------
 * Computes the LU decomposition of an n by n matrix A
 * 
 * Parameters:
 *   n:
 *     Dimensions of the A matrix.
 *
 *   A:
 *     An n by n matrix to be decomposed.
 *
 *   L, U, perm:
 *     Output buffers.
 *     L and U are n by n arrays and perm is the permutation vector of n elements.
 * 
 * Requirements:
 *   n > 0
 *   A is n by n
 *   L is n by n
 *   U is n by n
 *   perm has length n
 *   The memory regions occupied by A, L, U, and perm do not overlap
 * 
 * Outputs:
 *   U is an upper triangular n by n matrix.
 *   L is a lower triangular n by n matrix.
 *   perm is a permutation vector of length n.
 * 
 *   Outputs remain unchanged on failure.
 * 
 * Returns:
 *   NUMERICAL_STATUS_SUCCESS on success.
 *   NUMERICAL_STATUS_INVALID_ARGUMENT if an argument is invalid.
 *   NUMERICAL_STATUS_NONFINITE_ARGUMENT if an argument is non-finite.
 *   NUMERICAL_STATUS_ALLOCATION_FAILED if allocation fails.
 *   NUMERICAL_STATUS_NUMERICAL_FAILURE on numerical failure.
*/
numerical_status lu_decomposition(
  size_t n,
  const double (*A)[n],
  double (*L)[n],
  double (*U)[n],
  size_t *perm
);



/*
 * Function:  lu_solver 
 * ----------------------------
 * Function that solves Ax = b using LU decomposition
 * 
 * Parameters:
 *   n:
 *     Dimensions of the A matrix.
 *
 *   A:
 *     An n by n matrix.
 * 
 *   b:
 *     A vector of length n.
 *
 *   x:
 *     Output buffer for the solution to the system.
 * 
 * Requirements:
 *   A is n by n
 *   n > 0
 *   b has length n.
 *   x has length n.
 *   The memory regions occupied by A and b must not overlap.
 *   The memory regions occupied by A and x must not overlap.
 *   The memory regions occupied by b and x may overlap.
 *   A must be nonsingular for the system to have a unique solution.
 * 
 * Outputs:
 *   x contains n elements
 *   x remains unchanged on failure
 * 
 * Returns:
 *   NUMERICAL_STATUS_SUCCESS on success.
 *   NUMERICAL_STATUS_INVALID_ARGUMENT if an argument is invalid.
 *   NUMERICAL_STATUS_NONFINITE_ARGUMENT if an argument is non-finite.
 *   NUMERICAL_STATUS_ALLOCATION_FAILED if allocation fails.
 *   NUMERICAL_STATUS_NUMERICAL_FAILURE on numerical failure.
*/
numerical_status lu_solver(
  size_t n,
  const double (*A)[n],
  const double *b,
  double *x
);



/*
 * Function:  lu_least_squares 
 * ---------------------------
 * Computes the least squares solution for an n by m matrix A
 * and an n element vector b using normal equations and LU decomposition
 * 
 * Parameters:
 *   n:
 *     Dimensions of the A matrix.
 * 
 *   m:
 *     Dimensions of the A matrix.
 *
 *   A:
 *     An n by m matrix.
 * 
 *   b:
 *     A vector of length n.
 *
 *   x:
 *     Output buffer for the solution to the system.
 * 
 * Requirements:
 *   n >= m
 *   m > 0
 *   A is n by m
 *   b has length n
 *   x has length m
 *   The memory regions occupied by A and b must not overlap.
 *   The memory regions occupied by A and x must not overlap.
 *   The memory regions occupied by b and x may overlap.
 * 
 * Outputs:
 *   x contains m elements
 *   x remains unchanged on failure
 * 
 * Returns:
 *   NUMERICAL_STATUS_SUCCESS on success.
 *   NUMERICAL_STATUS_INVALID_ARGUMENT if an argument is invalid.
 *   NUMERICAL_STATUS_NONFINITE_ARGUMENT if an argument is non-finite.
 *   NUMERICAL_STATUS_ALLOCATION_FAILED if allocation fails.
 *   NUMERICAL_STATUS_NUMERICAL_FAILURE on numerical failure.
*/
numerical_status lu_least_squares(
  size_t n,
  size_t m,
  const double (*A)[m],
  const double *b,
  double *x
);



#endif
