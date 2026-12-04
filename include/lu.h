#ifndef LU_H
#define LU_H

#include <stddef.h>

#include "numerical_status.h"



/*
 * Function:  lu_decomposition 
 * ---------------------------
 * Computes the LU decomposition of an n by n matrix A
 * 
 * Requirements:
 *   n > 0 (precondition)
 *   A, L, U, and perm must reference valid, appropriately sized arrays (precondition)
 *   The memory regions occupied by A, L, U, and perm do not overlap (precondition)
 * 
 * Outputs:
 *   U is n by n
 *   L is n by n
 *   perm contains n elements
 *   U, L, and perm remain unchanged on failure
 * 
 * Returns: an appropriate status code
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
 * Requirements:
 *   A is n by n
 *   n != 0 (precondition)
 *   A, b, and x must reference valid, appropriately sized arrays (precondition)
 *   The memory regions occupied by A, and b and x do not overlap (precondition)
 *   b and x can refrence overlapping regions
 * 
 * Outputs:
 *   x contains n elements
 *   x remains unchanged on failure
 * 
 * Returns: an appropriate status code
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
numerical_status lu_least_squares(
  size_t n,
  size_t m,
  const double (*A)[m],
  const double *b,
  double *x
);



#endif
