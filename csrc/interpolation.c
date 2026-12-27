#include <stddef.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>

#include "interpolation.h"
#include "numerical_validate.h"

#define PI 3.14159265358979323846



static inline double lagrange_basis(size_t n, const double *x, size_t i, double t) {
  double return_value = 1;
  for (size_t j = 0; j < n; j++) {
    if (j == i)
      continue;
    
    return_value *= (t - x[j]) / (x[i] - x[j]);
  }

  return return_value;
}



numerical_status lagrange(size_t n, const double *x, const double *y, size_t samples, double *p) {
  numerical_status result = NUMERICAL_STATUS_INTERNAL_ERROR;
  double *p_work = NULL;

  if (!all_nonnull(3, x, y, p) || n == 0 || samples < 2) {
    result = NUMERICAL_STATUS_INVALID_ARGUMENT;
    goto cleanup;
  }

  if (!safe_allocation_size(samples, sizeof *p_work)) {
    result = NUMERICAL_STATUS_ALLOCATION_FAILED;
    goto cleanup;
  }

  p_work = malloc(samples * sizeof *p_work);
  if (p_work == NULL) {
    result = NUMERICAL_STATUS_ALLOCATION_FAILED;
    goto cleanup;
  }

  double dt = (x[n-1] - x[0]) / (samples - 1);

  for (size_t j = 0; j < samples; j++) {
    p_work[j] = 0;
    double t = x[0] + (double)j * dt;
    
    for (size_t i = 0; i < n; i++) {
      p_work[j] += y[i] * lagrange_basis(n, x, i, t);
    }
    if (!isfinite(p_work[j])) {
      result = NUMERICAL_STATUS_NUMERICAL_FAILURE;
      goto cleanup;
    }
  }

  for (size_t i = 0; i < samples; i++) {
    p[i] = p_work[i];
  }

  result = NUMERICAL_STATUS_SUCCESS;

cleanup:
  free(p_work);

  return result;
}



static inline void divided_differences(size_t n, const double *x, const double *y, double *coef) {
  for (size_t i = 0; i < n; i++) {
    coef[i] = y[i];
  }

  for (size_t j = 1; j < n; j++) {
    for (size_t i = n - 1; i >= j; i--) {
      coef[i] = (coef[i] - coef[i - 1]) / (x[i] - x[i - j]);
    }
  }
}



numerical_status newton(size_t n, const double *x, const double *y, size_t samples, double *p) {
  numerical_status result = NUMERICAL_STATUS_INTERNAL_ERROR;
  double *coef = NULL;
  double *p_work = NULL;

  if (!all_nonnull(3, x, y, p) || n == 0 || samples < 2) {
    result = NUMERICAL_STATUS_INVALID_ARGUMENT;
    goto cleanup;
  }

  if (!safe_allocation_size(n, sizeof *coef) ||
      !safe_allocation_size(samples, sizeof *p_work)
  ) {
    result = NUMERICAL_STATUS_ALLOCATION_FAILED;
    goto cleanup;
  }

  coef = malloc(n * sizeof *coef);
  p_work = malloc(samples * sizeof *p_work);
  
  if (coef == NULL || p_work == NULL) {
    result = NUMERICAL_STATUS_ALLOCATION_FAILED;
    goto cleanup;
  }

  divided_differences(n, x, y, coef);

  double dt = (x[n-1] - x[0]) / (samples - 1);

  for (size_t j = 0; j < samples; j++) {
    double t = x[0] + (double)j * dt;

    p_work[j] = coef[n - 1];

    for (size_t i = n - 1; i-- > 0;) {
      p_work[j] = coef[i] + (t - x[i]) * p_work[j];
    }

    if (!isfinite(p_work[j])) {
      result = NUMERICAL_STATUS_NUMERICAL_FAILURE;
      goto cleanup;
    }
  }

  for (size_t i = 0; i < samples; i++) {
    p[i] = p_work[i];
  }

  result = NUMERICAL_STATUS_SUCCESS;

cleanup:
  free(coef);
  free(p_work);

  return result;
}



numerical_status chebyshev_nodes(double start, double end, size_t n, double *nodes) {
  if (nodes == NULL || !isfinite(start) || !isfinite(end) || end <= start || n == 0)
    return NUMERICAL_STATUS_INVALID_ARGUMENT;

  for (size_t i = 0; i < n; i++) {
    nodes[i] = cos((2.0 * (double)(n - i) - 1.0)*PI / (2.0 * (double)n));
    nodes[i] = (start * 0.5 + end * 0.5) + (end * 0.5 - start * 0.5)*nodes[i];
  }

  return NUMERICAL_STATUS_SUCCESS;
}
