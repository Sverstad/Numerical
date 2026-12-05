#ifndef ODE_H
#define ODE_H

#include <stddef.h>
#include <stdbool.h>

#include "numerical_status.h"



/*
 * Function:  euler
 * ----------------
 * Computes a solution to a differential equation using Euler's method.
 *
 * Parameters:
 *   n:
 *     Number of equations in the differential equation system.
 * 
 *   f:
 *     Function on the form dydt = f(t, y) that returns false on numerical failure.
 * 
 *   y0:
 *     Array of n initial values for the solution vector.
 * 
 *   a:
 *     Beginning of the interval.
 * 
 *   b:
 *     End of the interval.
 *
 *   samples:
 *     Number of equally spaced points to calculate on the interval [a, b].
 * 
 *   result:
 *     Pointer to a writable array of samples vectors, each containing n doubles.
 *
 * Requirements:
 *   - n is not equal to 0.
 *   - samples is at least 2.
 *   - a and b are finite.
 *   - f references a valid function that takes a double t, double *y and double *dydt, and returns a bool.
 *   - y0 references an array of at least n doubles.
 *   - result references a writable array of samples vectors, each containing n doubles.
 *
 * Outputs:
 *   result contains the calculated vectors equally spaced on the interval.
 *
 * Returns:
 *   NUMERICAL_STATUS_SUCCESS on success.
 *   NUMERICAL_STATUS_ALLOCATION_FAILED is allocation fails.
 *   NUMERICAL_STATUS_INVALID_ARGUMENT if an argument is invalid.
 *   NUMERICAL_STATUS_NUMERICAL_FAILURE if the a computed y(t) is non-finite.
 */
numerical_status euler(
  size_t n,
  bool (*f)(double t, double *y, double *dydt),
  const double *y0,
  double a,
  double b,
  size_t samples,
  double (*result)[n]
);



/*
 * Function:  rk4
 * --------------
 * Computes a solution to a differential equation using 4th order Runge-Kutta.
 *
 * Parameters:
 *   n:
 *     Number of equations in the differential equation system.
 * 
 *   f:
 *     Function on the form dydt = f(t, y) that returns false on numerical failure.
 * 
 *   y0:
 *     Array of n initial values for the solution vector.
 * 
 *   a:
 *     Beginning of the interval.
 * 
 *   b:
 *     End of the interval.
 *
 *   samples:
 *     Number of equally spaced points to calculate on the interval [a, b].
 * 
 *   result:
 *     Pointer to a writable array of samples vectors, each containing n doubles.
 *
 * Requirements:
 *   - n is not equal to 0.
 *   - samples is at least 2.
 *   - a and b are finite.
 *   - f references a valid function that takes a double t, double *y and double *dydt, and returns a bool.
 *   - y0 references an array of at least n doubles.
 *   - result references a writable array of samples vectors, each containing n doubles.
 *
 * Outputs:
 *   result contains the calculated vectors equally spaced on the interval.
 *
 * Returns:
 *   NUMERICAL_STATUS_SUCCESS on success.
 *   NUMERICAL_STATUS_ALLOCATION_FAILED is allocation fails.
 *   NUMERICAL_STATUS_INVALID_ARGUMENT if an argument is invalid.
 *   NUMERICAL_STATUS_NUMERICAL_FAILURE if the a computed y(t) is non-finite.
 */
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
