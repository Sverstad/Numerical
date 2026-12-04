#include <stddef.h>
#include <stdint.h>

#include "bezier.h"
#include "numerical_validate.h"



static inline bool valid_args(size_t n, size_t samples) {
  return samples >= 2 &&
  n != 0 &&
  safe_allocation_size(n, samples) &&
  safe_allocation_size(n * samples, sizeof(double));
}



static inline void bernstein1D(
  const double *x,
  const size_t i,
  const size_t samples,
  double *p
) {
  const double a = x[0];
  const double b = 3 * (x[1] - x[0]);
  const double c = 3 * (x[2] - x[1]) - b;
  const double d = x[3] - x[0] - b - c;

  size_t offset = samples * i;
  for (size_t j = 0; j < samples; j++) {
    const double t = j / (double)(samples - 1);
    const size_t k = offset + j;

    p[k] = a + t * (b + t * (c + t * d));
  }
}



static inline void de_casteljau1D(
  const double *x,
  const size_t i,
  const size_t samples,
  double *p
) {
  size_t offset = samples * i;
  for (size_t j = 0; j < samples; j++) {
    const double t = j / (double)(samples - 1);
    const size_t k = offset + j;

    const double a = x[0] + (x[1] - x[0]) * t;
    const double b = x[1] + (x[2] - x[1]) * t;
    const double c = x[2] + (x[3] - x[2]) * t;

    const double d = a + (b - a) * t;
    const double e = b + (c - b) * t;

    p[k] = d + (e - d) * t;
  }
}



numerical_status bernstein(
  const double (*matrix)[8],
  const size_t n,
  const size_t samples,
  double *xp,
  double *yp
) {
  if (!all_nonnull(3, matrix, xp, yp))
    return NUMERICAL_STATUS_INVALID_ARGUMENT;

  if (!valid_args(n, samples))
    return NUMERICAL_STATUS_INVALID_ARGUMENT;

  for (size_t i = 0; i < n; i++) {
    const double x[] = {matrix[i][0], matrix[i][2], matrix[i][4], matrix[i][6]};
    const double y[] = {matrix[i][1], matrix[i][3], matrix[i][5], matrix[i][7]};

    bernstein1D(x, i, samples, xp);
    bernstein1D(y, i, samples, yp);
  }

  return NUMERICAL_STATUS_SUCCESS;
}



numerical_status space_bernstein(
  const double (*matrix)[12],
  const size_t n,
  const size_t samples,
  double *xp,
  double *yp,
  double *zp
) {
  if (!all_nonnull(4, matrix, xp, yp, zp))
    return NUMERICAL_STATUS_INVALID_ARGUMENT;

  if (!valid_args(n, samples))
    return NUMERICAL_STATUS_INVALID_ARGUMENT;

  for (size_t i = 0; i < n; i++) {
    const double x[] = {matrix[i][0], matrix[i][3], matrix[i][6], matrix[i][9]};
    const double y[] = {matrix[i][1], matrix[i][4], matrix[i][7], matrix[i][10]};
    const double z[] = {matrix[i][2], matrix[i][5], matrix[i][8], matrix[i][11]};

    bernstein1D(x, i, samples, xp);
    bernstein1D(y, i, samples, yp);
    bernstein1D(z, i, samples, zp);
  }

  return NUMERICAL_STATUS_SUCCESS;
}



numerical_status de_casteljau(
  const double (*matrix)[8],
  const size_t n,
  const size_t samples,
  double *xp,
  double *yp
) {
  if (!all_nonnull(3, matrix, xp, yp))
    return NUMERICAL_STATUS_INVALID_ARGUMENT;

  if (!valid_args(n, samples))
    return NUMERICAL_STATUS_INVALID_ARGUMENT;

  for (size_t i = 0; i < n; i++) {
    const double x[] = {matrix[i][0], matrix[i][2], matrix[i][4], matrix[i][6]};
    const double y[] = {matrix[i][1], matrix[i][3], matrix[i][5], matrix[i][7]};

    de_casteljau1D(x, i, samples, xp);
    de_casteljau1D(y, i, samples, yp);
  }

  return NUMERICAL_STATUS_SUCCESS;
}



numerical_status space_de_casteljau(
  const double (*matrix)[12],
  const size_t n,
  const size_t samples,
  double *xp,
  double *yp,
  double *zp
) {
  if (!all_nonnull(4, matrix, xp, yp, zp))
    return NUMERICAL_STATUS_INVALID_ARGUMENT;
  
  if (!valid_args(n, samples))
    return NUMERICAL_STATUS_INVALID_ARGUMENT;
  
  for (size_t i = 0; i < n; i++) {
    const double x[] = {matrix[i][0], matrix[i][3], matrix[i][6], matrix[i][9]};
    const double y[] = {matrix[i][1], matrix[i][4], matrix[i][7], matrix[i][10]};
    const double z[] = {matrix[i][2], matrix[i][5], matrix[i][8], matrix[i][11]};

    de_casteljau1D(x, i, samples, xp);
    de_casteljau1D(y, i, samples, yp);
    de_casteljau1D(z, i, samples, zp);
  }

  return NUMERICAL_STATUS_SUCCESS;
}
