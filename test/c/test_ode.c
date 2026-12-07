#include <stdio.h>
#include <math.h>
#include <float.h>
#include <stdint.h>
#include <string.h>

#define TEST_NAME "test_ode.c"
#define TOL 1e-2

#include "test_utils.h"
#include "ode.h"

typedef numerical_status (*funcptr)(
  size_t,
  bool (*)(double, double*, double*),
  const double *,
  double,
  double,
  size_t,
  double (*)[]
);

TestStats stats = {0, 0};
char *algorithm;

static bool constant(double t, double *y, double *dydt) {
  (void)t;
  (void)y;
  dydt[0] = 5.0;
  return true;
}

static bool linear(double t, double *y, double *dydt) {
  (void)y;
  dydt[0] = t;
  return true;
}

static bool exponential(double t, double *y, double *dydt) {
  (void)t;
  dydt[0] = y[0];
  return true;
}

static bool decay(double t, double *y, double *dydt) {
  (void)t;
  dydt[0] = -y[0];
  return true;
}

static bool oscillator(double t, double *y, double *dydt) {
  (void)t;
  dydt[0] = y[1];
  dydt[1] = -y[0];
  return true;
}

static bool always_fail(double t, double *y, double *dydt) {
  (void)t;
  (void)y;
  (void)dydt;
  return false;
}

static bool produce_nan(double t, double *y, double *dydt) {
  (void)t;
  (void)y;
  dydt[0] = NAN;
  return true;
}

static bool produce_inf(double t, double *y, double *dydt) {
  (void)t;
  (void)y;
  dydt[0] = INFINITY;
  return true;
}



static void test_correctness(funcptr func){
  numerical_status status;

  size_t samples = 101;
  double a = 0.0;
  double b = 1.0;

  double result1[samples][1];
  double result2[samples][2];

  double y0[] = {2.0};
  status = func(1, constant, y0, a, b, samples, result1);
  TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);

  for (size_t i = 0; i < samples; i++) {
    double t = a + i * (b - a) / (samples - 1);
    double expected = 2.0 + 5.0 * t;

    TEST_ASSERT_NEAR(result1[i][0], expected);
  }

  y0[0] = 0.0;
  status = func(1, linear, y0, a, b, samples, result1);
  TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);

  for (size_t i = 0; i < samples; i++) {
    double t = a + i * (b - a) / (samples - 1);
    double expected = 0.5 * t * t;

    TEST_ASSERT_NEAR(result1[i][0], expected);
  }

  y0[0] = 1.0;
  status = func(1, exponential, y0, a, b, samples, result1);
  TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);

  for (size_t i = 0; i < samples; i++) {
    double t = a + i * (b - a) / (samples - 1);
    double expected = exp(t);

    TEST_ASSERT_NEAR(result1[i][0], expected);
  }

  y0[0] = 1.0;

  status = func(1, decay, y0, a, b, samples, result1);
  TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);

  for (size_t i = 0; i < samples; i++) {
    double t = a + i * (b - a) / (samples - 1);
    double expected = exp(-t);

    TEST_ASSERT_NEAR(result1[i][0], expected);
  }

  double y0_[] = {1.0, 0.0};

  status = func(2, oscillator, y0_, a, b, samples, result2);
  TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);

  for (size_t i = 0; i < samples; i++) {
    double t = a + i * (b - a) / (samples - 1);

    TEST_ASSERT_NEAR(result2[i][0], cos(t));
    TEST_ASSERT_NEAR(result2[i][1], -sin(t));
  }

  TEST_ASSERT_EQUAL(y0_[0], 1.0);
  TEST_ASSERT_EQUAL(y0_[1], 0.0);
}

static void test_invalid_arguments(funcptr func){
  numerical_status status;

  double result[2][1] = {{3.0},{4.0}};
  double y0[] = {0};

  status = func(0, linear, y0, 0, 1, 2, result);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(1, NULL, y0, 0, 1, 2, result);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(1, linear, NULL, 0, 1, 2, result);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(1, linear, y0, 0, 1, 2, NULL);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(1, linear, y0, 0, 1, 1, result);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(1, linear, y0, NAN, 1, 2, result);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(1, linear, y0, INFINITY, 1, 2, result);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(1, linear, y0, 0, NAN, 2, result);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(1, linear, y0, 0, INFINITY, 2, result);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(1, linear, y0, 0, 1, NAN, result);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(1, linear, y0, 0, 1, INFINITY, result);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  TEST_ASSERT_EQUAL(result[0][0], 3.0);
  TEST_ASSERT_EQUAL(result[1][0], 4.0);
}

static void test_numerical_failure(funcptr func){
  numerical_status status;

  double result[2][1] = {{3.0},{4.0}};
  double y0[] = {0};

  status = func(1, always_fail, y0, 0, 1, 2, result);
  TEST_ASSERT(status == NUMERICAL_STATUS_NUMERICAL_FAILURE);

  status = func(1, produce_nan, y0, 0, 1, 2, result);
  TEST_ASSERT(status == NUMERICAL_STATUS_NUMERICAL_FAILURE);

  status = func(1, produce_inf, y0, 0, 1, 2, result);
  TEST_ASSERT(status == NUMERICAL_STATUS_NUMERICAL_FAILURE);

  TEST_ASSERT_EQUAL(result[0][0], 3.0);
  TEST_ASSERT_EQUAL(result[1][0], 4.0);
}



int main(int argc, char **argv) {
   bool show_stats = false;

  if (argc > 1 && strcmp(argv[1], "--stats") == 0) {
    show_stats = true;
  }

  algorithm = "euler";
  test_correctness(euler);
  test_invalid_arguments(euler);
  test_numerical_failure(euler);

  algorithm = "rk4";
  test_correctness(rk4);
  test_invalid_arguments(rk4);
  test_numerical_failure(rk4);

  if (show_stats) {
    printf("[STATS] %d %d\n", stats.total, stats.failed);
  }

  if (stats.failed > 0) {
    return EXIT_FAILURE;
  }

  printf("[PASS] %s\n", TEST_NAME);
  return EXIT_SUCCESS;
}
