#include <stdio.h>
#include <math.h>
#include <stdint.h>
#include <string.h>

#define TEST_NAME "test_derivatives.c"
#define TOL 1e-5

#include "test_utils.h"
#include "derivatives.h"

typedef numerical_status (*funcptr)(double (*)(double), double, double, double *);



TestStats stats = {0, 0};
char *algorithm;
double h = 1e-5;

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

static double not_a_number(double x) {
  (void)x;
  return NAN;
}

static double positive_infinity(double x) {
  (void)x;
  return INFINITY;
}

static double negative_infinity(double x) {
  (void)x;
  return -INFINITY;
}



static void test_correctness_first(funcptr func) {
  numerical_status status;

  double derivative = 0;

  status = func(&square, 2.0, h, &derivative);
  TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);
  TEST_ASSERT_NEAR(derivative, 4);

  status = func(&square, 0.0, h, &derivative);
  TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);
  TEST_ASSERT_NEAR(derivative, 0);

  status = func(&cubic, 2.0, h, &derivative);
  TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);
  TEST_ASSERT_NEAR(derivative, 12);

  status = func(&constant, 2.0, h, &derivative);
  TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);
  TEST_ASSERT_NEAR(derivative, 0);

  status = func(&exponential, 2.0, h, &derivative);
  TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);
  TEST_ASSERT_NEAR(derivative, exp(2.0));

  status = func(&sine, 1.0, h, &derivative);
  TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);
  TEST_ASSERT_NEAR(derivative, cos(1.0));

  status = func(&square, -2.0, h, &derivative);
  TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);
  TEST_ASSERT_NEAR(derivative, -4);

  status = func(&cubic, -2.0, h, &derivative);
  TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);
  TEST_ASSERT_NEAR(derivative, 12);
}



static void test_correctness_second(funcptr func) {
  numerical_status status;

  double derivative = 0;

  status = func(&square, 2.0, h, &derivative);
  TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);
  TEST_ASSERT_NEAR(derivative, 2);

  status = func(&square, 0.0, h, &derivative);
  TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);
  TEST_ASSERT_NEAR(derivative, 2);

  status = func(&cubic, 2.0, h, &derivative);
  TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);
  TEST_ASSERT_NEAR(derivative, 12);

  status = func(&constant, 2.0, h, &derivative);
  TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);
  TEST_ASSERT_NEAR(derivative, 0);

  status = func(&exponential, 2.0, h, &derivative);
  TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);
  TEST_ASSERT_NEAR(derivative, exp(2.0));

  status = func(&sine, 1.0, h, &derivative);
  TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);
  TEST_ASSERT_NEAR(derivative, -sin(1.0));

  status = func(&square, -2.0, h, &derivative);
  TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);
  TEST_ASSERT_NEAR(derivative, 2);

  status = func(&cubic, -2.0, h, &derivative);
  TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);
  TEST_ASSERT_NEAR(derivative, -12);
}



static void test_invalid_arguments(funcptr func) {
  numerical_status status;

  double derivative = 0.0;

  status = func(NULL, 2.0, h, &derivative);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(&cubic, 2.0, 0.0, &derivative);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(&cubic, 2.0, -1.0, &derivative);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(&cubic, 2.0, NAN, &derivative);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(&cubic, 2.0, INFINITY, &derivative);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(&cubic, NAN, h, &derivative);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(&cubic, INFINITY, h, &derivative);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(&cubic, 2.0, h, NULL);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  TEST_ASSERT(derivative == 0.0);
}



static void test_numerical_failure(funcptr func) {
  numerical_status status;

  double derivative = 0.0;

  status = func(&not_a_number, 2.0, h, &derivative);
  TEST_ASSERT(status == NUMERICAL_STATUS_NUMERICAL_FAILURE);

  status = func(&positive_infinity, 2.0, h, &derivative);
  TEST_ASSERT(status == NUMERICAL_STATUS_NUMERICAL_FAILURE);

  status = func(&negative_infinity, 2.0, h, &derivative);
  TEST_ASSERT(status == NUMERICAL_STATUS_NUMERICAL_FAILURE);

  TEST_ASSERT(derivative == 0.0);
}



int main(int argc, char **argv) {
   bool show_stats = false;

  if (argc > 1 && strcmp(argv[1], "--stats") == 0) {
    show_stats = true;
  }
  
  algorithm = "three_point_first_derivative";
  test_correctness_first(three_point_first);
  test_invalid_arguments(three_point_first);
  test_numerical_failure(three_point_first);

  algorithm = "three_point_second_derivative";
  test_correctness_second(three_point_second);
  test_invalid_arguments(three_point_second);
  test_numerical_failure(three_point_second);

  if (show_stats) {
    printf("[STATS] %d %d\n", stats.total, stats.failed);
  }

  if (stats.failed > 0) {
    return EXIT_FAILURE;
  }

  printf("[PASS] %s\n", TEST_NAME);
  return EXIT_SUCCESS;
}
