#include <stddef.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>
#include <float.h>
#include <stdbool.h>

#include "numerical_status.h"



/*
 * Function:  swap_columns 
 * -----------------------
 * Helper function that swaps two columns in a matrix
*/
static inline void swap_columns(
  size_t n_rows,
  size_t row_width,
  double (*A)[row_width],
  size_t col1,
  size_t col2
) {
  for (size_t i = 0; i < n_rows; i++) {
    double tmp = A[i][col1];
    A[i][col1] = A[i][col2];
    A[i][col2] = tmp;
  }
}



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
) {
  numerical_status result = NUMERICAL_STATUS_INTERNAL_ERROR;
  bool transpose = false;
  size_t n_work = n;
  size_t m_work = m;
  double (*B_work)[r] = NULL;
  double (*U_work)[r] = NULL;
  double *sigma_work = NULL;
  double (*V_work)[r] = NULL;

  if (n == 0 || m == 0 || r != (n < m ? n : m) ||
      max_sweeps == 0 || A == NULL || U == NULL || sigma == NULL || V == NULL) {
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

  if (n < m) {
    transpose = true;
    n_work = m;
    m_work = n;
  }

  if (
    m_work > SIZE_MAX / sizeof(double) ||
    r > SIZE_MAX / sizeof(double) ||
    n_work > SIZE_MAX / sizeof *B_work ||
    n_work > SIZE_MAX / sizeof *U_work ||
    r > SIZE_MAX / sizeof *sigma_work ||
    m_work > SIZE_MAX / sizeof *V_work
  ) {
    result = NUMERICAL_STATUS_ALLOCATION_FAILED;
    goto cleanup;
  }

  B_work = malloc(n_work * sizeof *B_work);
  U_work = malloc(n_work * sizeof *U_work);
  sigma_work = malloc(r * sizeof *sigma_work);
  V_work = malloc(m_work * sizeof *V_work);

  if (B_work == NULL || U_work == NULL || sigma_work == NULL || V_work == NULL) {
    result = NUMERICAL_STATUS_ALLOCATION_FAILED;
    goto cleanup;
  }

  if (!transpose) {
    for (size_t i = 0; i < n_work; i++) {
      for (size_t j = 0; j < m_work; j++) {
        B_work[i][j] = A[i][j];
      }
    }
  } else {
    for (size_t i = 0; i < n_work; i++) {
      for (size_t j = 0; j < m_work; j++) {
        B_work[i][j] = A[j][i];
      }
    }
  }

  for (size_t i = 0; i < m_work; i++) {
    for (size_t j = 0; j < m_work; j++) {
      V_work[i][j] = (i == j) ? 1.0 : 0.0;
    }
  }


  /* one sided Jacobi SVD */
  bool converged = false;

  for (size_t sweep = 0; sweep < max_sweeps; sweep++) {
    bool rotated = false;

    for (size_t p = 0; p < m_work; p++) {
      for (size_t q = p + 1; q < m_work; q++) {

        double alpha = 0.0;
        double beta = 0.0;
        double gamma = 0.0;

        /* computing the column norms squared and their dot product */
        for (size_t i = 0; i < n_work; i++) {
          double bp = B_work[i][p];
          double bq = B_work[i][q];

          alpha += bp * bp;
          beta  += bq * bq;
          gamma += bp * bq;
        }
        if (!isfinite(alpha) || !isfinite(beta) || !isfinite(gamma)) {
          result = NUMERICAL_STATUS_NUMERICAL_FAILURE;
          goto cleanup;
        }

        /* zero columns don't need rotation */
        if (alpha == 0.0 || beta == 0.0) {
          continue;
        }

        /* comparing normalized dot products */
        double norm_p = sqrt(alpha);
        double norm_q = sqrt(beta);
        if (fabs(gamma) / norm_p / norm_q <= DBL_EPSILON) {
          continue;
        }

        /* computing the Jacobi rotation */
        double tau = (0.5 * beta - 0.5 * alpha) / gamma;
        if (!isfinite(tau)) {
          result = NUMERICAL_STATUS_NUMERICAL_FAILURE;
          goto cleanup;
        }

        double t = copysign(1.0, tau) / (fabs(tau) + hypot(1.0, tau));
        double c = 1.0 / hypot(1.0, t);
        double s = c * t;

        if (!isfinite(s)) {
          result = NUMERICAL_STATUS_NUMERICAL_FAILURE;
          goto cleanup;
        }

        /* rotating columns p and q of B */
        for (size_t i = 0; i < n_work; i++) {
          double bp = B_work[i][p];
          double bq = B_work[i][q];

          B_work[i][p] = c * bp - s * bq;
          B_work[i][q] = s * bp + c * bq;

          if (!isfinite(B_work[i][p]) || !isfinite(B_work[i][q])) {
            result = NUMERICAL_STATUS_NUMERICAL_FAILURE;
            goto cleanup;
          }
        }

        /* applying the same rotation to V */
        for (size_t i = 0; i < m_work; i++) {
          double vp = V_work[i][p];
          double vq = V_work[i][q];

          V_work[i][p] = c * vp - s * vq;
          V_work[i][q] = s * vp + c * vq;

          if (!isfinite(V_work[i][p]) || !isfinite(V_work[i][q])) {
            result = NUMERICAL_STATUS_NUMERICAL_FAILURE;
            goto cleanup;
          }
        }

        rotated = true;
      }
    }

    if (!rotated) {
      converged = true;
      break;
    }
  }

  if (!converged) {
    result = NUMERICAL_STATUS_NUMERICAL_FAILURE;
    goto cleanup;
  }

  /* computing singular values as the norms of the columns of B */
  for (size_t j = 0; j < r; j++) {
    double norm = 0.0;

    for (size_t i = 0; i < n_work; i++) {
      norm = hypot(norm, B_work[i][j]);
    }
    if (!isfinite(norm)) {
      result = NUMERICAL_STATUS_NUMERICAL_FAILURE;
      goto cleanup;
    }

    sigma_work[j] = norm;
  }

  /* sorting singular values in descending order */
  for (size_t i = 0; i < r; i++) {
    size_t largest = i;

    for (size_t j = i + 1; j < r; j++) {
      if (sigma_work[j] > sigma_work[largest]) {
        largest = j;
      }
    }

    if (largest != i) {
      double tmp_sigma = sigma_work[i];
      sigma_work[i] = sigma_work[largest];
      sigma_work[largest] = tmp_sigma;

      swap_columns(n_work, r, B_work, i, largest);
      swap_columns(m_work, r, V_work, i, largest);
    }
  }

  /* constructing the left singular vectors */
  for (size_t j = 0; j < r; j++) {
    if (sigma_work[j] > 0.0) {
      for (size_t i = 0; i < n_work; i++) {
        U_work[i][j] = B_work[i][j] / sigma_work[j];
      }
      continue;
    }

    bool found = false;

    for (size_t candidate = 0; candidate < n_work && !found; candidate++) {
      for (size_t i = 0; i < n_work; i++) {
        U_work[i][j] = (i == candidate) ? 1.0 : 0.0;
      }

      /* modified gram schmidt */
      for (size_t k = 0; k < j; k++) {
        double dot = 0.0;

        for (size_t i = 0; i < n_work; i++) {
          dot += U_work[i][j] * U_work[i][k];
        }

        if (!isfinite(dot)) {
          result = NUMERICAL_STATUS_NUMERICAL_FAILURE;
          goto cleanup;
        }

        for (size_t i = 0; i < n_work; i++) {
          U_work[i][j] -= dot * U_work[i][k];
        }
      }

      /* computing the norm of the residual candidate */
      double norm = 0.0;

      for (size_t i = 0; i < n_work; i++) {
        norm = hypot(norm, U_work[i][j]);
      }
      if (!isfinite(norm)) {
        result = NUMERICAL_STATUS_NUMERICAL_FAILURE;
        goto cleanup;
      }

      /* accepting a sufficiently nonzero candidate */
      if (norm > DBL_EPSILON * (double)n_work) {
        for (size_t i = 0; i < n_work; i++) {
          U_work[i][j] /= norm;
        }

        found = true;
      }
    }

    if (!found) {
      result = NUMERICAL_STATUS_NUMERICAL_FAILURE;
      goto cleanup;
    }
  }

  for (size_t j = 0; j < r; j++) {
    sigma[j] = sigma_work[j];
  }

  if (!transpose) {
    for (size_t i = 0; i < n; i++) {
      for (size_t j = 0; j < r; j++) {
        U[i][j] = U_work[i][j];
      }
    }

    for (size_t i = 0; i < m; i++) {
      for (size_t j = 0; j < r; j++) {
        V[i][j] = V_work[i][j];
      }
    }
  } else {
    for (size_t i = 0; i < m; i++) {
      for (size_t j = 0; j < r; j++) {
        V[i][j] = U_work[i][j];
      }
    }

    for (size_t i = 0; i < n; i++) {
      for (size_t j = 0; j < r; j++) {
        U[i][j] = V_work[i][j];
      }
    }
  }

  result = NUMERICAL_STATUS_SUCCESS;

cleanup:
  free(B_work);
  free(U_work);
  free(sigma_work);
  free(V_work);

  return result;
}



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
) {
  numerical_status result = NUMERICAL_STATUS_INTERNAL_ERROR;
  double (*U)[m] = NULL;
  double *sigma = NULL;
  double (*V)[m] = NULL;
  double *x_work_intermediate = NULL;
  double *x_work_final = NULL;

  if (m == 0 || n < m || A == NULL || b == NULL || x == NULL) {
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
    m > SIZE_MAX / sizeof(double) ||
    n > SIZE_MAX / sizeof *U ||
    m > SIZE_MAX / sizeof *sigma ||
    m > SIZE_MAX / sizeof *V ||
    m > SIZE_MAX / sizeof *x_work_intermediate ||
    m > SIZE_MAX / sizeof *x_work_final
  ) {
    result = NUMERICAL_STATUS_ALLOCATION_FAILED;
    goto cleanup;
  }

  U = malloc(n * sizeof *U);
  sigma = malloc(m * sizeof *sigma);
  V = malloc(m * sizeof *V);
  x_work_intermediate = malloc(m * sizeof *x_work_intermediate);
  x_work_final = malloc(m * sizeof *x_work_final);

  if (U == NULL || sigma == NULL || V == NULL ||
    x_work_intermediate == NULL || x_work_final == NULL) {
    result = NUMERICAL_STATUS_ALLOCATION_FAILED;
    goto cleanup;
  }

  result = sv_decomposition(n, m, m, A, U, sigma, V, 100);
  if (result != NUMERICAL_STATUS_SUCCESS) {
    goto cleanup;
  }

  /* calculating tolerance for pseudoinverse */
  const double tol = DBL_EPSILON * n * sigma[0];
  if (!isfinite(tol)) {
    result = NUMERICAL_STATUS_NUMERICAL_FAILURE;
    goto cleanup;
  }

  /* calculating x = V sigma^+ U^T b */
  /* calculating y = U^T b */
  for (size_t j = 0; j < m; j++) {
    x_work_intermediate[j] = 0.0;

    for (size_t i = 0; i < n; i++) {
      x_work_intermediate[j] += U[i][j] * b[i];
    }

    if (!isfinite(x_work_intermediate[j])) {
      result = NUMERICAL_STATUS_NUMERICAL_FAILURE;
      goto cleanup;
    }
  }

  /* calculating z = sigma^+ y */
  for (size_t i = 0; i < m; i++) {
    if (sigma[i] > tol) {
      x_work_intermediate[i] /= sigma[i];
    } else {
      x_work_intermediate[i] = 0.0;
    }

    if (!isfinite(x_work_intermediate[i])) {
      result = NUMERICAL_STATUS_NUMERICAL_FAILURE;
      goto cleanup;
    }
  }

  /* calculating x = Vz */
  for (size_t i = 0; i < m; i++) {
    double sum = 0.0;
    for (size_t j = 0; j < m; j++) {
      sum += V[i][j] * x_work_intermediate[j];
    }

    if (!isfinite(sum)) {
      result = NUMERICAL_STATUS_NUMERICAL_FAILURE;
      goto cleanup;
    }

    x_work_final[i] = sum;
  }

  for (size_t i = 0; i < m; i++) {
    x[i] = x_work_final[i];
  }

  result = NUMERICAL_STATUS_SUCCESS;

cleanup:
  free(U);
  free(sigma);
  free(V);
  free(x_work_intermediate);
  free(x_work_final);

  return result;
}
