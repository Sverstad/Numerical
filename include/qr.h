#ifndef QR_H
#define QR_H

#include <stddef.h>

#include "numerical_status.h"



/**
 * @brief Computes the QR decomposition of an n by m matrix A.
 *
 * @param n Dimensions of the A matrix.
 * @param m Dimensions of the A matrix.
 * @param A An n by m matrix to be decomposed.
 * @param Q An n by m matrix.
 * @param R An m by m matrix.
 *
 * @note The value n must be greater than or equal to m.
 * @note The value m must be greater than zero.
 * @note The matrices A, Q and R must reference valid, appropriately sized arrays.
 * @note The memory regions occupied by A, Q and R must not overlap.
 * @note The output matrix Q has dimensions n by m.
 * @note The output matrix R has dimensions m by m.
 * @note Outputs remain unchanged on failure.
 *
 * @return NUMERICAL_STATUS_SUCCESS on success.
 * @return NUMERICAL_STATUS_INVALID_ARGUMENT if an argument is invalid.
 * @return NUMERICAL_STATUS_NONFINITE_ARGUMENT if an argument is non-finite.
 * @return NUMERICAL_STATUS_ALLOCATION_FAILED if allocation fails.
 * @return NUMERICAL_STATUS_NUMERICAL_FAILURE on numerical failure.
 */
numerical_status qr_decomposition(
  size_t n,
  size_t m,
  const double (*A)[m],
  double (*Q)[m],
  double (*R)[m]
);



/**
 * @brief Computes the least squares solution for an n by m matrix A and
 *        an n-element vector b using QR decomposition.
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
numerical_status qr_least_squares(
  size_t n,
  size_t m,
  const double (*A)[m],
  const double *b,
  double *x
);



#endif
