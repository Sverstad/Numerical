#include <stddef.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>
#include <float.h>

#include "numerical_status.h"



/*
 * Function:  swap_rows 
 * --------------------
 * Helper function that swaps two rows in a matrix
*/
static inline void swap_rows(
  size_t row_width,
  size_t swapped_elements,
  double (*A)[row_width],
  size_t row1,
  size_t row2
) {
  for (size_t i = 0; i < swapped_elements; i++) {
    double tmp = A[row1][i];
    A[row1][i] = A[row2][i];
    A[row2][i] = tmp;
  }
}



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
) {
  numerical_status result = NUMERICAL_STATUS_INTERNAL_ERROR;
  double (*U_work)[n] = NULL;
  double (*L_work)[n] = NULL;
  size_t *perm_work = NULL;

  if (n == 0 || A == NULL || L == NULL || U == NULL || perm == NULL) {
    result = NUMERICAL_STATUS_INVALID_ARGUMENT;
    goto cleanup;
  }

  for (size_t i = 0; i < n; i++) {
    for (size_t j = 0; j < n; j++) {
      if (!isfinite(A[i][j])) {
        result = NUMERICAL_STATUS_NONFINITE_ARGUMENT;
        goto cleanup;
      }
    }
  }

  /* check allocation sizes for overflow */
  if (
    n > SIZE_MAX / sizeof(double) ||
    n > SIZE_MAX / sizeof *U_work ||
    n > SIZE_MAX / sizeof *L_work ||
    n > SIZE_MAX / sizeof *perm_work
  ) {
    result = NUMERICAL_STATUS_ALLOCATION_FAILED;
    goto cleanup;
  }

  L_work = malloc(n * sizeof *L_work);
  U_work = malloc(n * sizeof *U_work);
  perm_work = malloc(n * sizeof *perm_work);

  if (L_work == NULL || U_work == NULL || perm_work == NULL) {
    result = NUMERICAL_STATUS_ALLOCATION_FAILED;
    goto cleanup;
  }

  for (size_t i = 0; i < n; i++) {
    perm_work[i] = i;
    for (size_t j = 0; j < n; j++) {
      U_work[i][j] = A[i][j];
      L_work[i][j] = (i == j) ? 1.0 : 0.0;
    }
  }

  /* calculating the rank deficiency tolerance */
  double max_column_norm = 0.0;
  for (size_t j = 0; j < n; j++) {
    double norm = 0.0;
    for (size_t i = 0; i < n; i++) {
      norm = hypot(norm, A[i][j]);
    }

    if (!isfinite(norm)) {
      result = NUMERICAL_STATUS_NUMERICAL_FAILURE;
      goto cleanup;
    }

    if (norm > max_column_norm) {
      max_column_norm = norm;
    }
  }
  const double tol = DBL_EPSILON * n * max_column_norm;
  if (!isfinite(tol)) {
    result = NUMERICAL_STATUS_NUMERICAL_FAILURE;
    goto cleanup;
  }

  /* LU factorization */
  for (size_t k = 0; k < n; k++) {
    /* finds pivot */
    size_t pivot = k;
    for (size_t i = k + 1; i < n; i++) {
      if (fabs(U_work[i][k]) > fabs(U_work[pivot][k])) {
        pivot = i;
      }
    }

    if (fabs(U_work[pivot][k]) == 0.0) {
      result = NUMERICAL_STATUS_NUMERICAL_FAILURE;
      goto cleanup;
    }
    // if (fabs(U_work[pivot][k]) <= tol) {
    //   result = NUMERICAL_STATUS_NUMERICAL_FAILURE;
    //   goto cleanup;
    // }

    /* swap rows */
    if (pivot != k) {
      swap_rows(n, n, U_work, k, pivot);
      swap_rows(n, k, L_work, k, pivot);
      
      size_t tmp = perm_work[k];
      perm_work[k] = perm_work[pivot];
      perm_work[pivot] = tmp;
    }

    /* eliminate entries below the pivot */
    for (size_t i = k + 1; i < n; i++) {
      L_work[i][k] = U_work[i][k] / U_work[k][k];

      if (!isfinite(L_work[i][k])) {
          result = NUMERICAL_STATUS_NUMERICAL_FAILURE;
          goto cleanup;
      }

      U_work[i][k] = 0.0;

      for (size_t j = k + 1; j < n; j++) {
        U_work[i][j] -= L_work[i][k] * U_work[k][j];

        if (!isfinite(U_work[i][j])) {
          result = NUMERICAL_STATUS_NUMERICAL_FAILURE;
          goto cleanup;
        }
      }
    }
  }

  for (size_t i = 0; i < n; i++) {
    for (size_t j = 0; j < n; j++) {
      L[i][j] = L_work[i][j];
      U[i][j] = U_work[i][j];
    }
    perm[i] = perm_work[i];
  }  
  
  result = NUMERICAL_STATUS_SUCCESS;

cleanup:
  free(L_work);
  free(U_work);
  free(perm_work);

  return result;
}



/*
 * Function:  forward_substitution 
 * -------------------------------
 * Function that solves Lx = b
*/
static inline void forward_substitution(
  size_t n,
  const double (*L)[n],
  double *b,
  double *x,
  numerical_status *status
) {
  for (size_t i = 0; i < n; i++) {
    double sum = b[i];
    for (size_t j = i; j-- > 0;) {
      sum -= L[i][j] * x[j];
    }

    x[i] = sum / L[i][i];

    if (!isfinite(x[i])) {
      *status = NUMERICAL_STATUS_NUMERICAL_FAILURE;
      return;
    }
  }
}



/*
 * Function:  back_substitution 
 * ----------------------------
 * Function that solves Ux = b
*/
static inline void back_substitution(
  size_t n,
  const double (*U)[n],
  double *b,
  double *x,
  numerical_status *status
) {
  for (size_t i = n; i-- > 0;) {
    double sum = b[i];
    for (size_t j = i + 1; j < n; j++) {
      sum -= U[i][j] * x[j];
    }

    x[i] = sum / U[i][i];

    if (!isfinite(x[i])) {
      *status = NUMERICAL_STATUS_NUMERICAL_FAILURE;
      return;
    }
  }
}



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
){
  numerical_status result = NUMERICAL_STATUS_INTERNAL_ERROR;
  double (*L)[n] = NULL;
  double (*U)[n] = NULL;
  size_t *perm = NULL;
  double *x_work = NULL;

  if (n == 0 || b == NULL || x == NULL) {
    return NUMERICAL_STATUS_INVALID_ARGUMENT;
  }

  for (size_t i = 0; i < n; i++) {
    if (!isfinite(b[i])) {
      result = NUMERICAL_STATUS_NONFINITE_ARGUMENT;
      goto cleanup;
    }
  }

  if (
    n > SIZE_MAX / sizeof(double) ||
    n > SIZE_MAX / sizeof *L ||
    n > SIZE_MAX / sizeof *U ||
    n > SIZE_MAX / sizeof *perm ||
    n > SIZE_MAX / sizeof *x_work
  ) {
    return NUMERICAL_STATUS_ALLOCATION_FAILED;
  }

  L = malloc(n * sizeof *L);
  U = malloc(n * sizeof *U);
  perm = malloc(n * sizeof *perm);
  x_work = malloc(n * sizeof *x_work);

  if (L == NULL || U == NULL || perm == NULL || x_work == NULL) {
    result = NUMERICAL_STATUS_ALLOCATION_FAILED;
    goto cleanup;
  }

  result = NUMERICAL_STATUS_SUCCESS;

  result = lu_decomposition(n, A, L, U, perm);
  if (result != NUMERICAL_STATUS_SUCCESS) {
    goto cleanup;
  }

  for (size_t i = 0; i < n; i++) {
    x_work[i] = b[perm[i]];
  }

  forward_substitution(n, L, x_work, x_work, &result);
  if (result != NUMERICAL_STATUS_SUCCESS) {
    goto cleanup;
  }

  back_substitution(n, U, x_work, x_work, &result);
  if (result != NUMERICAL_STATUS_SUCCESS) {
    goto cleanup;
  }

  for (size_t i = 0; i < n; i++) {
    x[i] = x_work[i];
  }

  result = NUMERICAL_STATUS_SUCCESS;

cleanup:
  free(L);
  free(U);
  free(perm);
  free(x_work);

  return result;
}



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
) {
  numerical_status result = NUMERICAL_STATUS_INTERNAL_ERROR;
  double (*AT_A)[m] = NULL;
  double *at_b = NULL;

  if (m == 0 || n < m || A == NULL || b == NULL || x == NULL) {
    result = NUMERICAL_STATUS_INVALID_ARGUMENT;
    goto cleanup;
  }

  for (size_t i = 0; i < n; i++) {
    for (size_t j = 0; j < m; j++) {
      if (!isfinite(A[i][j])) {
        result = NUMERICAL_STATUS_NONFINITE_ARGUMENT;
        goto cleanup;
      }
    }
    if (!isfinite(b[i])) {
      result = NUMERICAL_STATUS_NONFINITE_ARGUMENT;
      goto cleanup;
    }
  }

  /* check allocation sizes for overflow */
  if (
    m > SIZE_MAX / sizeof(double) ||
    m > SIZE_MAX / sizeof *AT_A ||
    m > SIZE_MAX / sizeof *at_b
  ) {
    result = NUMERICAL_STATUS_ALLOCATION_FAILED;
    goto cleanup;
  }

  AT_A = malloc(m * sizeof *AT_A);
  at_b = malloc(m * sizeof *at_b);

  if (AT_A == NULL || at_b == NULL) {
    result = NUMERICAL_STATUS_ALLOCATION_FAILED;
    goto cleanup;
  }

  /* calculating A^TA */
  for (size_t i = 0; i < m; i++) {
    for (size_t j = i; j < m; j++){
      double sum = 0.0;
      for (size_t k = 0; k < n; k++) {
        sum += A[k][i] * A[k][j];
      }

      if (!isfinite(sum)) {
        result = NUMERICAL_STATUS_NUMERICAL_FAILURE;
        goto cleanup;
      }

      AT_A[i][j] = sum;
      AT_A[j][i] = sum;
    }
  }

  /* calculating A^Tb */
  for (size_t i = 0; i < m; i++) {
    double sum = 0.0;
    for (size_t j = 0; j < n; j++) {
      sum += A[j][i] * b[j];
    }

    if (!isfinite(sum)) {
      result = NUMERICAL_STATUS_NUMERICAL_FAILURE;
      goto cleanup;
    }

    at_b[i] = sum;
  }

  /* solving A^TAx = A^Tb using LU and forward/back substitution */
  result = NUMERICAL_STATUS_SUCCESS;

  result = lu_solver(m, AT_A, at_b, x);
  if (result != NUMERICAL_STATUS_SUCCESS) {
    goto cleanup;
  }

cleanup:
  free(AT_A);
  free(at_b);

  return result;
}
