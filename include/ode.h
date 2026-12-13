#ifndef ODE_H
#define ODE_H

#include <stddef.h>
#include <stdbool.h>

#include "numerical_status.h"



/**
 * @brief Computes a solution to a differential equation using Euler's method.
 *
 * @param n       Number of equations in the differential equation system.
 * @param f       Function on the form dydt = f(t, y) that returns false on numerical failure.
 * @param y0      Array of n initial values for the solution vector.
 * @param a       Beginning of the interval.
 * @param b       End of the interval.
 * @param samples Number of equally spaced points to calculate on the interval [a, b].
 * @param result  Pointer to a writable array of samples vectors, each containing n doubles.
 *
 * @note The number of equations n must not be equal to zero.
 * @note The number of samples must be at least two.
 * @note The values a and b must be finite.
 * @note The function pointer f must reference a valid function that takes
 *       a double t, a double pointer y and a double pointer dydt, and returns a bool.
 * @note The array y0 must contain at least n doubles.
 * @note The pointer result must reference a writable array of samples vectors, each containing n doubles.
 * @note The array result contains the calculated vectors equally spaced on the interval.
 *
 * @return NUMERICAL_STATUS_SUCCESS on success.
 * @return NUMERICAL_STATUS_ALLOCATION_FAILED if allocation fails.
 * @return NUMERICAL_STATUS_INVALID_ARGUMENT if an argument is invalid.
 * @return NUMERICAL_STATUS_NUMERICAL_FAILURE if a computed y(t) is non-finite.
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



/**
 * @brief Computes a solution to a differential equation using fourth-order
 *        Runge-Kutta.
 *
 * @param n       Number of equations in the differential equation system.
 * @param f       Function on the form dydt = f(t, y) that returns false on numerical failure.
 * @param y0      Array of n initial values for the solution vector.
 * @param a       Beginning of the interval.
 * @param b       End of the interval.
 * @param samples Number of equally spaced points to calculate on the interval [a, b].
 * @param result  Pointer to a writable array of samples vectors, each containing n doubles.
 *
 * @note The number of equations n must not be equal to zero.
 * @note The number of samples must be at least two.
 * @note The values a and b must be finite.
 * @note The function pointer f must reference a valid function that takes
 *       a double t, a double pointer y and a double pointer dydt, and returns a bool.
 * @note The array y0 must contain at least n doubles.
 * @note The pointer result must reference a writable array of samples
 *       vectors, each containing n doubles.
 * @note The array result contains the calculated vectors equally spaced on the interval.
 *
 * @return NUMERICAL_STATUS_SUCCESS on success.
 * @return NUMERICAL_STATUS_ALLOCATION_FAILED if allocation fails.
 * @return NUMERICAL_STATUS_INVALID_ARGUMENT if an argument is invalid.
 * @return NUMERICAL_STATUS_NUMERICAL_FAILURE if a computed y(t) is non-finite.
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
