#include <stdio.h>
#include <math.h>
#include <stdint.h>
#include <float.h>
#include <string.h>

#define TEST_NAME "test_quadrature.c"
#define TOL 1e-4

#include "test_utils.h"
#include "quadrature.h"

typedef numerical_status (*funcptr)(double (*)(double), size_t, double, double, double *);


TestStats stats = {0, 0};
char *algorithm;

static double linear(double x) {
  return 2.0 * x - 1.0;
}

double square(double x) {
  return x * x;
}

double cubic(double x)
{
  return x * x * x;
}

double constant(double x) {
  (void)x;
  return 5.0;
}

double exponential(double x) {
  return exp(x);
}

static double sine(double x) {
  return sin(x);
}



static void test_correctness(funcptr func) {
  numerical_status status;

  double area;

  status = func(linear, 100, 0, 1, &area);
  TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);
  TEST_ASSERT_NEAR(area, 0.0);

  status = func(square, 100, 0, 1, &area);
  TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);
  TEST_ASSERT_NEAR(area, 0.3333333333333333);

  status = func(cubic, 100, 0, 1, &area);
  TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);
  TEST_ASSERT_NEAR(area, 0.25);

  status = func(constant, 100, 0, 1, &area);
  TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);
  TEST_ASSERT_NEAR(area, 5.0);

  status = func(exponential, 100, 0, 1, &area);
  TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);
  TEST_ASSERT_NEAR(area, 1.718281828459045);

  status = func(sine, 100, 0, 1, &area);
  TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);
  TEST_ASSERT_NEAR(area, 1.0 -cos(1));
}

static void test_invalid_arguments(funcptr func) {
  numerical_status status;

  double area = 12.0;

  status = func(NULL, 100, 0, 1, &area);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(linear, 0, 0, 1, &area);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(linear, 100, NAN, 1, &area);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(linear, 100, INFINITY, 1, &area);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(linear, 100, 0, NAN, &area);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(linear, 100, 0, INFINITY, &area);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(linear, 100, 0, 1, NULL);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  TEST_ASSERT_EQUAL(area, 12);
}

static void test_numerical_failure(funcptr func) {
  numerical_status status;

  double area = 12.0;

  status = func(constant, 100, -DBL_MAX, DBL_MAX, &area);
  TEST_ASSERT(status == NUMERICAL_STATUS_NUMERICAL_FAILURE);

  TEST_ASSERT_EQUAL(area, 12);
}



int main(int argc, char **argv) {
   bool show_stats = false;

  if (argc > 1 && strcmp(argv[1], "--stats") == 0) {
    show_stats = true;
  }

  algorithm = "trapez";
  test_correctness(trapez);
  test_invalid_arguments(trapez);
  test_numerical_failure(trapez);

  algorithm = "simpsons";
  test_correctness(simpsons);
  test_invalid_arguments(simpsons);
  test_numerical_failure(simpsons);


  if (show_stats) {
    printf("[STATS] %d %d\n", stats.total, stats.failed);
  }

  if (stats.failed > 0) {
    return EXIT_FAILURE;
  }

  printf("[PASS] %s\n", TEST_NAME);
  return EXIT_SUCCESS;
}
