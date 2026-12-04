#ifndef QR_H
#define QR_H

#include <stddef.h>

#include "numerical_status.h"



/*
 * Function:  qr_decomposition 
 * ---------------------------
 * Computes the QR decomposition of an n by m matrix A
 * 
 * Requirements:
 *   n >= m > 0
 *   m > 0 (precondition)
 *   A, Q, and R must reference valid, appropriately sized arrays (precondition)
 *   The memory regions occupied by A, Q, and R do not overlap (precondition)
 * 
 * Outputs:
 *   Q is n by m
 *   R is m by m
 *   Q and R remain unchanged on failure
 * 
 * Returns: an appropriate status code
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
 * Requirements:
 *   n >= m
 *   m > 0 (precondition)
 *   A, b, and x must reference valid, appropriately sized arrays (precondition)
 *   The memory regions occupied by A, b, and x do not overlap (precondition)
 * 
 * Outputs:
 *   x contains m elements
 *   x remains unchanged on failure
 * 
 * Returns: an appropriate status code
*/
numerical_status qr_least_squares(
  size_t n,
  size_t m,
  const double (*A)[m],
  const double *b,
  double *x
);



#endif
