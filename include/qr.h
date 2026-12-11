#ifndef QR_H
#define QR_H

#include <stddef.h>

#include "numerical_status.h"



/*
 * Function:  qr_decomposition 
 * ---------------------------
 * Computes the QR decomposition of an n by m matrix A
 * 
 * Parameters:
 *   n:
 *     Dimensions of the A matrix.
 * 
 *   m:
 *     Dimensions of the A matrix.
 *
 *   A:
 *     An n by m matrix to be decomposed.
 * 
 *   Q:
 *     A n by m matrix.
 * 
 *   R:
 *     A m by m matrix.
 * 
 * Requirements:
 *   n >= m
 *   m > 0
 *   A, Q, and R must reference valid, appropriately sized arrays
 *   The memory regions occupied by A, Q, and R do not overlap
 * 
 * Outputs:
 *   Q is n by m
 *   R is m by m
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
numerical_status qr_decomposition(
  size_t n,
  size_t m,
  const double (*A)[m],
  double (*Q)[m],
  double (*R)[m]
);



/*
 * Function:  qr_least_squares 
 * ---------------------------
 * Computes the least squares solution for an n by m matrix A
 * and an n element vector b using QR decomposition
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
numerical_status qr_least_squares(
  size_t n,
  size_t m,
  const double (*A)[m],
  const double *b,
  double *x
);



#endif
