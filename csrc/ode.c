#include <stddef.h>
#include <stdint.h>
#include <math.h>
#include <stdbool.h>
#include <stdlib.h>

#include "ode.h"
#include "numerical_validate.h"



static inline bool add_vectors(size_t n, double *v1, double k, double *v2, double *result) {
  for (size_t i = 0; i < n; i++) {
    result[i] = v1[i] + k * v2[i];

    if (!isfinite(result[i])) {
      return false;
    }
  }

  return true;
}



numerical_status euler(
  size_t n,
  bool (*f)(double t, double *y, double *dydt),
  const double *y0,
  double a,
  double b,
  size_t samples,
  double (*result)[n]
) {
  numerical_status status = NUMERICAL_STATUS_INTERNAL_ERROR;
  double h;
  double (*result_work)[n] = NULL;
  double *dydt = NULL;
  double t;

  if (!all_nonnull(3, f, y0, result) || !isfinite(a) || !isfinite(b) || n == 0 || samples < 2) {
    return NUMERICAL_STATUS_INVALID_ARGUMENT;
  }

  h = (b - a) / (samples - 1);
  if (!isfinite(h)) {
    return NUMERICAL_STATUS_INVALID_ARGUMENT;
  }

  if (!safe_allocation_size(n, sizeof *dydt)) {
    status = NUMERICAL_STATUS_ALLOCATION_FAILED;
    goto cleanup;
  }

  if (!safe_allocation_size(samples, sizeof *result_work)) {
    status = NUMERICAL_STATUS_ALLOCATION_FAILED;
    goto cleanup;
  }

  dydt = malloc(n * sizeof *dydt);
  result_work = malloc(samples * sizeof *result_work);

  if (dydt == NULL || result_work == NULL) {
    status = NUMERICAL_STATUS_ALLOCATION_FAILED;
    goto cleanup;
  }

  for (size_t i = 0; i < n; i++) {
    result_work[0][i] = y0[i];
  }

  for (size_t i = 0; i < samples - 1; i++) {
    t = a + h * i;

    if (
      !f(t, result_work[i], dydt) ||
      !add_vectors(n, result_work[i], h, dydt, result_work[i+1])
    ) {
      status = NUMERICAL_STATUS_NUMERICAL_FAILURE;
      goto cleanup;
    }
  }

  status = NUMERICAL_STATUS_SUCCESS;

  for (size_t i = 0; i < samples; i++) {
    for (size_t j = 0; j < n; j++) {
      result[i][j] = result_work[i][j];
    }
  }

cleanup:
  free(result_work);
  free(dydt);

  return status;
}



numerical_status rk4(
  size_t n,
  bool (*f)(double t, double *y, double *dydt),
  const double *y0,
  double a,
  double b,
  size_t samples,
  double (*result)[n]
) {
  numerical_status status = NUMERICAL_STATUS_INTERNAL_ERROR;
  double h;
  double (*result_work)[n] = NULL;
  double t;
  double *k1 = NULL;
  double *k2 = NULL;
  double *k3 = NULL;
  double *k4 = NULL;
  double *tmp = NULL;

  if (!all_nonnull(3, f, y0, result) || !isfinite(a) || !isfinite(b) || n == 0 || samples < 2) {
    return NUMERICAL_STATUS_INVALID_ARGUMENT;
  }

  h = (b - a) / (samples - 1);

  if (!isfinite(h)) {
    return NUMERICAL_STATUS_INVALID_ARGUMENT;
  }

  if (
    !all_safe_allocation_size(
    n, 5,
    sizeof *k1, sizeof *k2, sizeof *k3, sizeof *k4,
    sizeof*tmp
  )
) {
    status = NUMERICAL_STATUS_ALLOCATION_FAILED;
    goto cleanup;
  }

  if (!safe_allocation_size(samples, sizeof *result_work)) {
    status = NUMERICAL_STATUS_ALLOCATION_FAILED;
    goto cleanup;
  }

  result_work = malloc(samples * sizeof *result_work);
  k1 = malloc(n * sizeof *k1);
  k2 = malloc(n * sizeof *k2);
  k3 = malloc(n * sizeof *k3);
  k4 = malloc(n * sizeof *k4);
  tmp = malloc(n * sizeof *tmp);

  if (!all_nonnull(6, result_work, k1, k2, k3, k4, tmp)) {
    status = NUMERICAL_STATUS_ALLOCATION_FAILED;
    goto cleanup;
  }

  for (size_t i = 0; i < n; i++) {
    result_work[0][i] = y0[i];
  }

  for (size_t i = 0; i < samples - 1; i++) {
    t = a + h * i;

    if (
      !f(t, result_work[i], k1) ||
      !add_vectors(n, result_work[i], h/2, k1, tmp) ||
      !f(t + h/2, tmp, k2) ||
      !add_vectors(n, result_work[i], h/2, k2, tmp) ||
      !f(t + h/2, tmp, k3) ||
      !add_vectors(n, result_work[i], h, k3, tmp) ||
      !f(t + h, tmp, k4) ||
      !add_vectors(n, k1, 2.0, k2, tmp) ||
      !add_vectors(n, tmp, 2.0, k3, tmp) ||
      !add_vectors(n, tmp, 1.0, k4, tmp) ||
      !add_vectors(n, result_work[i], h/6, tmp, result_work[i+1])
    ) {
      status = NUMERICAL_STATUS_NUMERICAL_FAILURE;
      goto cleanup;
    }
  }

  status = NUMERICAL_STATUS_SUCCESS;

  for (size_t i = 0; i < samples; i++) {
    for (size_t j = 0; j < n; j++) {
      result[i][j] = result_work[i][j];
    }
  }

cleanup:
  free(result_work);
  free(k1);
  free(k2);
  free(k3);
  free(k4);
  free(tmp);

  return status;
}
