#include <stddef.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>
#include <float.h>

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
) {
  numerical_status result = NUMERICAL_STATUS_INTERNAL_ERROR;
  double *v = NULL;
  double (*Q_work)[m] = NULL;
  double (*R_work)[m] = NULL;

  if (m == 0 || n < m || A == NULL || Q == NULL || R == NULL) {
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
  }

  /* check allocation sizes for overflow */
  if (
    n > SIZE_MAX / sizeof(double) ||
    m > SIZE_MAX / sizeof(double) ||
    n > SIZE_MAX / sizeof *v ||
    n > SIZE_MAX / sizeof *Q_work ||
    m > SIZE_MAX / sizeof *R_work
  ) {
    result = NUMERICAL_STATUS_ALLOCATION_FAILED;
    goto cleanup;
  }

  v = malloc(n * sizeof *v);
  Q_work = malloc(n * sizeof *Q_work);
  R_work = malloc(m * sizeof *R_work);

  if (v == NULL || Q_work == NULL || R_work == NULL) {
    result = NUMERICAL_STATUS_ALLOCATION_FAILED;
    goto cleanup;
  }

  for (size_t i = 1; i < m; i++) {
    for (size_t j = 0; j < i; j++) {
      R_work[i][j] = 0.0;
    }
  }

  /* calculating the rank deficiency tolerance */
  double max_column_norm = 0.0;
  for (size_t j = 0; j < m; j++) {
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

  /* applying modified gram schmidt */
  for (size_t j = 0; j < m; j++) {
    for (size_t k = 0; k < n; k++) {
      v[k] = A[k][j];
    }

    /* projecting v onto each basis vector */
    for (size_t i = 0; i < j; i++) {
      double inner_product = 0.0;
      for (size_t k = 0; k < n; k++) {
        inner_product += Q_work[k][i] * v[k];
      }
      if (!isfinite(inner_product)) {
        result = NUMERICAL_STATUS_NUMERICAL_FAILURE;
        goto cleanup;
      }
      R_work[i][j] = inner_product;

      /* removing the component of v in basis direction */
      for (size_t k = 0; k < n; k++) {
        v[k] -= R_work[i][j] * Q_work[k][i];
      }
    }

    /* normalizing v and storing in Q */
    double norm = 0.0;
    for (size_t k = 0; k < n; k++) {
      norm = hypot(norm, v[k]);
    }
    if (!isfinite(norm)) {
      result = NUMERICAL_STATUS_NUMERICAL_FAILURE;
      goto cleanup;
    }
    R_work[j][j] = norm;

    /* rejecting linearly dependent columns */
    if (R_work[j][j] <= tol) {
      result = NUMERICAL_STATUS_NUMERICAL_FAILURE;
      goto cleanup;
    }

    for (size_t k = 0; k < n; k++) {
      Q_work[k][j] = v[k] / R_work[j][j];
    }
  }

  for (size_t i = 0; i < n; i++) {
    for (size_t j = 0; j < m; j++) {
      Q[i][j] = Q_work[i][j];
    }
  }
  for (size_t i = 0; i < m; i++) {
    for (size_t j = 0; j < m; j++) {
      R[i][j] = R_work[i][j];
    }
  }
  
  result = NUMERICAL_STATUS_SUCCESS;

cleanup:
  free(v);
  free(Q_work);
  free(R_work);

  return result;
}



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
) {
  numerical_status result = NUMERICAL_STATUS_INTERNAL_ERROR;
  double (*Q)[m] = NULL;
  double (*R)[m] = NULL;
  double *qt_b = NULL;
  double *x_work = NULL;

  if (m == 0 || n < m || b == NULL || x == NULL) {
    result = NUMERICAL_STATUS_INVALID_ARGUMENT;
    goto cleanup;
  }

  for (size_t i = 0; i < n; i++) {
    if (!isfinite(b[i])) {
      result = NUMERICAL_STATUS_NONFINITE_ARGUMENT;
      goto cleanup;
    }
  }

  /* check allocation sizes for overflow */
  if (
    n > SIZE_MAX / sizeof(double) ||
    m > SIZE_MAX / sizeof(double) ||
    n > SIZE_MAX / sizeof *Q ||
    m > SIZE_MAX / sizeof *R ||
    m > SIZE_MAX / sizeof *qt_b ||
    m > SIZE_MAX / sizeof *x_work
  ) {
    result = NUMERICAL_STATUS_ALLOCATION_FAILED;
    goto cleanup;
  }

  Q = malloc(n * sizeof *Q);
  R = malloc(m * sizeof *R);
  qt_b = malloc(m * sizeof *qt_b);
  x_work = malloc(m * sizeof *x_work);

  if (Q == NULL || R == NULL || qt_b == NULL || x_work == NULL) {
    result = NUMERICAL_STATUS_ALLOCATION_FAILED;
    goto cleanup;
  }

  result = qr_decomposition(n, m, A, Q, R);
  if (result != NUMERICAL_STATUS_SUCCESS) {
    goto cleanup;
  }

  /* calculating Q^T b */
  for (size_t i = 0; i < m; i++) {
    double sum = 0.0;
    for (size_t j = 0; j < n; j++) {
      sum += b[j] * Q[j][i];
    }
    if (!isfinite(sum)) {
      result = NUMERICAL_STATUS_NUMERICAL_FAILURE;
      goto cleanup;
    }
    qt_b[i] = sum;
  }

  /* back substitution to solve Rx = Q^T b */
  for (size_t i = m; i-- > 0;) {
    double sum = qt_b[i];
    for (size_t j = i + 1; j < m; j++) {
      sum -= R[i][j] * x_work[j];
    }

    x_work[i] = sum / R[i][i];
    
    if (!isfinite(x_work[i])) {
      result = NUMERICAL_STATUS_NUMERICAL_FAILURE;
      goto cleanup;
    }
  }

  for (size_t i = 0; i < m; i++) {
    x[i] = x_work[i];
  }

  result = NUMERICAL_STATUS_SUCCESS;

cleanup:
  free(Q);
  free(R);
  free(qt_b);
  free(x_work);

  return result;
}
