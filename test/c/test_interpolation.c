#include <stdio.h>
#include <math.h>
#include <float.h>
#include <stdint.h>
#include <string.h>

#define TEST_NAME "test_interpolation.c"
#define PI 3.14159265358979323846

#include "test_utils.h"
#include "interpolation.h"

typedef numerical_status (*funcptr_interpolation)(size_t, const double *, const double *, size_t, double *);
typedef numerical_status (*funcptr_chebyshev)(double, double, size_t, double *);

double square(double x) {
  return x * x;
}

double cubic(double x)
{
  return x * x * x;
}



TestStats stats = {0, 0};
char *algorithm;



static void test_correctness_interpolation(funcptr_interpolation func) {
  numerical_status status;

  double x[10];
  double y[10];
  double p[100];

  for (size_t i = 0; i < 10; i++) {
    x[i] = i;
    y[i] = 2.0*i + 5;
  }

  status = func(10, x, y, 100, p);
  TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);
  for (size_t i = 0; i < 100; i++) {
    double xi = 9.0 * (double)i / 99.0;

    TEST_ASSERT_NEAR(p[i], 2.0 * xi + 5.0);
  }

  for (size_t i = 0; i < 10; i++) {
    y[i] = square(i);
  }

  status = func(10, x, y, 100, p);
  TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);
  for (size_t i = 0; i < 100; i++) {
    double xi = 9.0 * (double)i / 99.0;

    TEST_ASSERT_NEAR(p[i], square(xi));
  }

  for (size_t i = 0; i < 10; i++) {
    y[i] = cubic(i);
  }

  status = func(10, x, y, 100, p);
  TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);
  for (size_t i = 0; i < 100; i++) {
    double xi = 9.0 * (double)i / 99.0;

    TEST_ASSERT_NEAR(p[i], cubic(xi));
  }

  for (size_t i = 0; i < 10; i++) {
    y[i] = 5.0;
  }

  status = func(10, x, y, 100, p);
  TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);
  for (size_t i = 0; i < 100; i++) {
    TEST_ASSERT_NEAR(p[i], 5);
  }
}



static void test_invalid_arguments_interpolation(funcptr_interpolation func) {
  numerical_status status;

  double x[10];
  double y[10];
  double p[100];

  for (size_t i = 0; i < 10; i++) {
    x[i] = (double)i;
    y[i] = 0;
  }

  for (size_t i = 0; i < 100; i++) {
    p[i] = 10.0;
  }

  status = func(0, x, y, 100, p);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(10, NULL, y, 100, p);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(10, x, NULL, 100, p);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(10, x, y, 100, NULL);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(10, x, y, 0, p);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(10, x, y, 1, p);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  for (size_t i = 0; i < 100; i++) {
    TEST_ASSERT_EQUAL(p[i], 10.0);
  }
}



static void test_numerical_failure_interpolation(funcptr_interpolation func) {
  numerical_status status;

  double x[] = {-DBL_MAX, 0, DBL_MAX};
  double y[] = {DBL_MAX, -DBL_MAX, DBL_MAX};
  double p[100];

  for (size_t i = 0; i < 100; i++) {
    p[i] = 10.0;
  }

  status = func(3, x, y, 100, p);
  TEST_ASSERT(status == NUMERICAL_STATUS_NUMERICAL_FAILURE);

  for (size_t i = 0; i < 100; i++) {
    TEST_ASSERT_EQUAL(p[i], 10.0);
  }
}



static void test_correctness_chebyshev(funcptr_chebyshev func) {
  numerical_status status;

  double nodes[10];
  double start = -5.0;
  double end = 5.0;
  size_t n = 10;

  status = func(start, end, n, nodes);

  TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);

  for (size_t i = 0; i < n; i++) {
    TEST_ASSERT(isfinite(nodes[i]));

    TEST_ASSERT(nodes[i] > start);
    TEST_ASSERT(nodes[i] < end);

    if (i > 0) {
      TEST_ASSERT(nodes[i] > nodes[i - 1]);
    }

    double expected = start + (end - start) / 2.0 * (
      1.0 - cos((2.0 * i + 1.0) * PI / (2.0 * n))
    );

    TEST_ASSERT_NEAR(nodes[i], expected);
  }

  for (size_t i = 0; i < n; i++) {
    TEST_ASSERT_NEAR(nodes[i] + nodes[n - 1 - i], start + end);
  }
}



static void test_invalid_arguments_chebyshev(funcptr_chebyshev func) {
  numerical_status status;

  double nodes[] = {1, 1, 1, 1, 1, 1, 1, 1, 1, 1};
  double expected[] = {1, 1, 1, 1, 1, 1, 1, 1, 1, 1};

  status = func(0.0, 10.0, 0, nodes);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(5.0, 5.0, 10, nodes);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(10.0, 5.0, 10, nodes);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(0.0, 10.0, 10, NULL);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(NAN, 10.0, 10, nodes);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(0.0, NAN, 10, nodes);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(INFINITY, 10.0, 10, nodes);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(0.0, INFINITY, 10, nodes);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  TEST_ASSERT_ARRAY_EQUAL(nodes, expected, 10);
}



int main(int argc, char **argv) {
   bool show_stats = false;

  if (argc > 1 && strcmp(argv[1], "--stats") == 0) {
    show_stats = true;
  }

  algorithm = "lagrange";
  test_correctness_interpolation(lagrange);
  test_invalid_arguments_interpolation(lagrange);
  test_numerical_failure_interpolation(lagrange);

  algorithm = "newton";
  test_correctness_interpolation(newton);
  test_invalid_arguments_interpolation(newton);
  test_numerical_failure_interpolation(newton);

  algorithm = "chebyshev";
  test_correctness_chebyshev(chebyshev_nodes);
  test_invalid_arguments_chebyshev(chebyshev_nodes);

  if (show_stats) {
    printf("[STATS] %d %d\n", stats.total, stats.failed);
  }

  if (stats.failed > 0) {
    return EXIT_FAILURE;
  }

  printf("[PASS] %s\n", TEST_NAME);
  return EXIT_SUCCESS;
}
