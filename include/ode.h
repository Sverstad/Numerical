#ifndef ODE_H
#define ODE_H

#include <stddef.h>
#include <stdbool.h>

#include "numerical_status.h"



numerical_status euler(
  size_t n,
  bool (*f)(double t, double *y, double *dydt),
  const double *y0,
  double a,
  double b,
  size_t samples,
  double (*result)[n]
);



numerical_status rk4(
  size_t n,
  bool (*f)(double t, double *y, double *dydt),
  const double *y0,
  double a,
  double b,
  size_t samples,
  double (*result)[n]
);



#endif
