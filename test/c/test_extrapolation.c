#include <stdio.h>
#include <math.h>
#include <stdint.h>
#include <float.h>
#include <string.h>

#define TEST_NAME "test_extrapolation.c"

#include "test_utils.h"
#include "extrapolation.h"



TestStats stats = {0, 0};
char *algorithm;

typedef numerical_status (*funcptr_richardson)(double, double, double *);
typedef numerical_status (*funcptr_romberg)(double, double, unsigned, double *);



static void test_correctness_richardson(funcptr_richardson func) {
  numerical_status status;

  double extrapolation = 0.0;

  status = func(5.0, 5.0, &extrapolation);
  TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);
  TEST_ASSERT_NEAR(extrapolation, 5.0);

  status = func(4.0, 2.0, &extrapolation);
  TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);
  TEST_ASSERT_NEAR(extrapolation, 4.666666666666667);

  status = func(-4.0, -2.0, &extrapolation);
  TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);
  TEST_ASSERT_NEAR(extrapolation, -4.666666666666667);

  status = func(0.0, 0.0, &extrapolation);
  TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);
  TEST_ASSERT_NEAR(extrapolation, 0.0);

  status = func(2.0, -2.0, &extrapolation);
  TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);
  TEST_ASSERT_NEAR(extrapolation, 3.333333333333333);
}



static void test_invalid_arguments_richardson(funcptr_richardson func) {
  numerical_status status;

  double extrapolation = 0.0;

  status = func(5.0, 5.0, NULL);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(NAN, 5.0, &extrapolation);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(INFINITY, 5.0, &extrapolation);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(5.0, NAN, &extrapolation);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(5.0, INFINITY, &extrapolation);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  TEST_ASSERT_EQUAL(extrapolation, 0.0);
}



static void test_numerical_failure_richardson(funcptr_richardson func) {
  numerical_status status;

  double extrapolation = 0.0;

  status = func(DBL_MAX, -DBL_MAX, &extrapolation);
  TEST_ASSERT(status == NUMERICAL_STATUS_NUMERICAL_FAILURE);

  TEST_ASSERT_EQUAL(extrapolation, 0.0);
}



static void test_correctness_romberg(funcptr_romberg func) {
  numerical_status status;

  double extrapolation = 0.0;

  status = func(5.0, 5.0, 1, &extrapolation);
  TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);
  TEST_ASSERT_NEAR(extrapolation, 5.0);

  status = func(4.0, 2.0, 1, &extrapolation);
  TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);
  TEST_ASSERT_NEAR(extrapolation, 4.666666666666667);

  status = func(4.0, 2.0, 2, &extrapolation);
  TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);
  TEST_ASSERT_NEAR(extrapolation, 4.133333333333333);

  status = func(4.0, 2.0, 3, &extrapolation);
  TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);
  TEST_ASSERT_NEAR(extrapolation, 4.031746031746032);

  status = func(-4.0, -2.0, 2, &extrapolation);
  TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);
  TEST_ASSERT_NEAR(extrapolation, -4.133333333333333);

  status = func(0.0, 0.0, 2, &extrapolation);
  TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);
  TEST_ASSERT_NEAR(extrapolation, 0.0);
}



static void test_invalid_arguments_romberg(funcptr_romberg func) {
  numerical_status status;

  double extrapolation = 0.0;

  status = func(5.0, 5.0, 2, NULL);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(NAN, 5.0, 2, &extrapolation);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(INFINITY, 5.0, 2, &extrapolation);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(5.0, NAN, 2, &extrapolation);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(5.0, INFINITY, 2, &extrapolation);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(5.0, 5.0, 0, &extrapolation);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  TEST_ASSERT_EQUAL(extrapolation, 0.0);
}

static void test_numerical_failure_romberg(funcptr_romberg func) {
  numerical_status status;

  double extrapolation = 0.0;

  status = func(DBL_MAX, -DBL_MAX, 2, &extrapolation);
  TEST_ASSERT(status == NUMERICAL_STATUS_NUMERICAL_FAILURE);

  TEST_ASSERT_EQUAL(extrapolation, 0.0);
}



int main(int argc, char **argv) {
   bool show_stats = false;

  if (argc > 1 && strcmp(argv[1], "--stats") == 0) {
    show_stats = true;
  }
  
  algorithm = "richardson";
  test_correctness_richardson(richardson);
  test_invalid_arguments_richardson(richardson);
  test_numerical_failure_richardson(richardson);

  algorithm = "romberg";
  test_correctness_romberg(romberg);
  test_invalid_arguments_romberg(romberg);
  test_numerical_failure_romberg(romberg);

  if (show_stats) {
    printf("[STATS] %d %d\n", stats.total, stats.failed);
  }

  if (stats.failed > 0) {
    return EXIT_FAILURE;
  }

  printf("[PASS] %s\n", TEST_NAME);
  return EXIT_SUCCESS;
}
