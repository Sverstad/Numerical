#define TEST_NAME "test_least_squares.c"
#include "test_utils.h"

#include <math.h>
#include <float.h>
#include <stdint.h>

#include "lu.h"
#include "qr.h"
#include "svd.h"

typedef numerical_status (*funcptr)(size_t, size_t, const double (*)[], const double *, double *);



TestStats stats = {0, 0};
char *algorithm;



static void test_correctness(funcptr func) {
  numerical_status status;

  {
    double A[3][2] = {
      {1.0, 0.0},
      {0.0, 1.0},
      {1.0, 1.0}
    };
    double b[3] = {2.0, 3.0, 5.0};
    double x[2] = {0.0, 0.0};

    double expected_x[2] = {2.0, 3.0};

    status = func(3, 2, A, b, x);
    TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);
    TEST_ASSERT_ARRAY_NEARLY_EQUAL(x, expected_x, 2);
  }

  {
    double A[3][2] = {
      {1.0, 0.0},
      {0.0, 1.0},
      {1.0, 1.0}
    };
    double b[3] = {2.0, 3.0, 6.0};
    double x[2] = {0.0, 0.0};

    double expected_x[2] = {7.0 / 3.0, 10.0 / 3.0};

    status = func(3, 2, A, b, x);
    TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);
    TEST_ASSERT_ARRAY_NEARLY_EQUAL(x, expected_x, 2);
  }

  {
    double A[4][3] = {
      {1.0, 0.0, 2.0},
      {0.0, 1.0, 1.0},
      {2.0, 1.0, 0.0},
      {1.0, 2.0, 1.0}
    };

    double b[4] = {7.0, 5.0, 4.0, 8.0};
    double x[3] = {0.0, 0.0, 0.0};

    double expected_x[3] = {1.0, 2.0, 3.0};

    status = func(4, 3, A, b, x);

    TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);
    TEST_ASSERT_ARRAY_NEARLY_EQUAL(x, expected_x, 3);
  }

  {
    double A[15][7] = {
      {1, 2, 0, 1, 0, 2, 1},
      {0, 1, 2, 0, 1, 1, 2},
      {2, 0, 1, 2, 1, 0, 1},
      {1, 1, 1, 1, 1, 1, 1},
      {2, 1, 0, 1, 2, 1, 0},
      {0, 2, 1, 1, 0, 1, 2},
      {1, 0, 2, 1, 2, 1, 0},
      {2, 1, 1, 0, 1, 2, 1},
      {1, 2, 1, 2, 0, 1, 0},
      {0, 1, 1, 2, 1, 2, 1},
      {2, 0, 2, 1, 1, 0, 2},
      {1, 1, 0, 2, 2, 1, 1},
      {0, 2, 1, 0, 2, 1, 1},
      {2, 1, 2, 1, 0, 1, 1},
      {1, 0, 1, 2, 1, 2, 2}
    };

    double b[15] = {
      28.0,
      33.0,
      25.0,
      28.0,
      24.0,
      31.0,
      27.0,
      31.0,
      22.0,
      37.0,
      31.0,
      34.0,
      30.0,
      27.0,
      43.0
    };

    double x[7] = {0.0};

    double expected_x[7] = {
      1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0
    };

    status = func(15, 7, A, b, x);

    TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);
    TEST_ASSERT_ARRAY_NEARLY_EQUAL(x, expected_x, 7);
  }
}



static void test_invalid_arguments(funcptr func) {
  numerical_status status;

  double A[3][2] = {
    {1.0, 0.0},
    {0.0, 1.0},
    {1.0, 1.0}
  };
  double b[3] = {2.0, 3.0, 5.0};
  double x[2] = {6.0, 7.0};

  double expected_x[2] = {6.0, 7.0};

  status = func(1, 2, A, b, x);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(0, 2, A, b, x);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(3, 0, A, b, x);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(3, 2, NULL, b, x);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(3, 2, A, NULL, x);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(3, 2, A, b, NULL);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  A[0][0] = NAN;
  status = func(3, 2, A, b, x);
  TEST_ASSERT(status == NUMERICAL_STATUS_NONFINITE_ARGUMENT);

  A[0][0] = INFINITY;
  status = func(3, 2, A, b, x);
  TEST_ASSERT(status == NUMERICAL_STATUS_NONFINITE_ARGUMENT);

  A[0][0] = -INFINITY;
  status = func(3, 2, A, b, x);
  TEST_ASSERT(status == NUMERICAL_STATUS_NONFINITE_ARGUMENT);

  b[0] = NAN;
  status = func(3, 2, A, b, x);
  TEST_ASSERT(status == NUMERICAL_STATUS_NONFINITE_ARGUMENT);

  b[0] = INFINITY;
  status = func(3, 2, A, b, x);
  TEST_ASSERT(status == NUMERICAL_STATUS_NONFINITE_ARGUMENT);

  b[0] = -INFINITY;
  status = func(3, 2, A, b, x);
  TEST_ASSERT(status == NUMERICAL_STATUS_NONFINITE_ARGUMENT);

  TEST_ASSERT_ARRAY_NEARLY_EQUAL(x, expected_x, 2);
}



static void test_numerical_failure(funcptr func) {
  numerical_status status;

  double A[3][2] = {
    {DBL_MAX, 0.0},
    {0.0, DBL_MAX},
    {DBL_MAX, DBL_MAX}
  };
  double b[3] = {DBL_MAX, 3.0, 5.0};
  double x[2] = {6.0, 7.0};

  double expected_x[2] = {6.0, 7.0};

  status = func(3, 2, A, b, x);
  TEST_ASSERT(status == NUMERICAL_STATUS_NUMERICAL_FAILURE);

  TEST_ASSERT_ARRAY_NEARLY_EQUAL(x, expected_x, 2);
}



int main(int argc, char **argv) {
  TEST_START();

  algorithm = "lu";
  test_correctness(lu_least_squares);
  test_invalid_arguments(lu_least_squares);
  test_numerical_failure(lu_least_squares);

  algorithm = "qr";
  test_correctness(qr_least_squares);
  test_invalid_arguments(qr_least_squares);
  test_numerical_failure(qr_least_squares);

  algorithm = "svd";
  test_correctness(sv_least_squares);
  test_invalid_arguments(sv_least_squares);
  test_numerical_failure(sv_least_squares);

  TEST_END();
}
