#ifndef SVD_H
#define SVD_H

#include <stddef.h>

#include "numerical_status.h"



/*
 * Function:  sv_decomposition
 * ---------------------------
 * Computes the SVD of an n by m matrix A
 * 
 * Requirements:
 *   n > 0 and m > 0 (precondition)
 *   r = min(n,m) (precondition)
 *   A, U, sigma, and V must reference valid, appropriately sized arrays (precondition)
 *   The memory regions occupied by A, U, sigma, and V do not overlap (precondition)
 * 
 * Outputs:
 *   U is n by r
 *   sigma contains r elements
 *   V is m by r
 *   U, sigma, and V remain unchanged on failure
 * 
 * Returns: an appropriate status code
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
numerical_status sv_least_squares(
  size_t n,
  size_t m,
  const double (*A)[m],
  const double *b,
  double *x
);



#endif
