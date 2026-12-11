#ifndef SVD_H
#define SVD_H

#include <stddef.h>

#include "numerical_status.h"



/*
 * Function:  sv_decomposition
 * ---------------------------
 * Computes the SVD of an n by m matrix A
 * 
 * Parameters:
 *   n:
 *     Dimensions of the A matrix.
 * 
 *   m:
 *     Dimensions of the A matrix.
 * 
 *   r:
 *     The smallest dimension of the A matrix.
 *
 *   A:
 *     An n by m matrix to be decomposed.
 * 
 *   U:
 *     A n by r matrix.
 * 
 *   sigma:
 *     A vector of r elements.
 * 
 *   V:
 *     A m by r matrix.
 * 
 * Requirements:
 *   n > 0
 *   m > 0
 *   r = min(n,m)
 *   A is n by m
 *   U is n by r
 *   V is m by r
 *   sigma contains r elements
 *   The memory regions occupied by A, U, sigma, and V do not overlap
 * 
 * Outputs:
 *   U is n by r
 *   sigma contains r elements
 *   V is m by r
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



/*
 * Function:  sv_least_squares
 * ---------------------------
 * Computes the least squares solution for an n by m matrix A
 * and an n element vector b using SVD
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
numerical_status sv_least_squares(
  size_t n,
  size_t m,
  const double (*A)[m],
  const double *b,
  double *x
);



#endif
