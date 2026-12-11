#define TEST_NAME "test_qr.c"
#include "test_utils.h"

#include <math.h>
#include <float.h>
#include <stdint.h>

#include "qr.h"

typedef numerical_status (*funcptr)(size_t, size_t, const double (*)[], double (*)[], double (*)[]);



TestStats stats = {0, 0};
char *algorithm;



static void test_correctness_decomposition(funcptr func) {
  numerical_status status;

  double A[3][2] = {
    {1.0, 1.0},
    {1.0, 0.0},
    {0.0, 1.0}
  };

  double Q[3][2] = {{0.0}};
  double R[2][2] = {{0.0}};

  double expected_Q[3][2] = {
    {1.0 / sqrt(2.0),  1.0 / sqrt(6.0)},
    {1.0 / sqrt(2.0), -1.0 / sqrt(6.0)},
    {0.0,               2.0 / sqrt(6.0)}
  };

  double expected_R[2][2] = {
    {sqrt(2.0), 1.0 / sqrt(2.0)},
    {0.0,       sqrt(3.0 / 2.0)}
  };

  status = func(3, 2, A, Q, R);

  TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);
  TEST_ASSERT_ARRAY_NEARLY_EQUAL(&Q[0][0], &expected_Q[0][0], 6);
  TEST_ASSERT_ARRAY_NEARLY_EQUAL(&R[0][0], &expected_R[0][0], 4);
}



static void test_invalid_arguments_decomposition(funcptr func) {
  numerical_status status;

  double A[3][2] = {
    {1.0, 1.0},
    {1.0, 0.0},
    {0.0, 1.0}
  };
  double Q[3][2] = {
    {5.0, 5.0},
    {5.0, 5.0},
    {5.0, 5.0}
  };
  double R[2][2] = {
    {7.0, 7.0},
    {7.0, 7.0}
  };

  double expected_Q[3][2] = {
    {5.0, 5.0},
    {5.0, 5.0},
    {5.0, 5.0}
  };
  double expected_R[2][2] = {
    {7.0, 7.0},
    {7.0, 7.0}
  };

  status = func(2, 3, A, Q, R);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(3, 0, A, Q, R);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(3, 2, NULL, Q, R);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(3, 2, A, NULL, R);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(3, 2, A, Q, NULL);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  A[0][0] = NAN;
  status = func(3, 2, A, Q, R);
  TEST_ASSERT(status == NUMERICAL_STATUS_NONFINITE_ARGUMENT);

  A[0][0] = INFINITY;
  status = func(3, 2, A, Q, R);
  TEST_ASSERT(status == NUMERICAL_STATUS_NONFINITE_ARGUMENT);

  A[0][0] = -INFINITY;
  status = func(3, 2, A, Q, R);
  TEST_ASSERT(status == NUMERICAL_STATUS_NONFINITE_ARGUMENT);

  TEST_ASSERT_ARRAY_EQUAL(&Q[0][0], &expected_Q[0][0], 6);
  TEST_ASSERT_ARRAY_EQUAL(&R[0][0], &expected_R[0][0], 4);
}



static void test_numerical_failure_decomposition(funcptr func) {
  numerical_status status;

  double A[3][2] = {
    {0.0, 0.0},
    {0.0, 0.0},
    {0.0, 0.0}
  };

  double Q[3][2] = {
    {5.0, 5.0},
    {5.0, 5.0},
    {5.0, 5.0}
  };

  double R[2][2] = {
    {7.0, 7.0},
    {7.0, 7.0}
  };

  double expected_Q[3][2] = {
    {5.0, 5.0},
    {5.0, 5.0},
    {5.0, 5.0}
  };

  double expected_R[2][2] = {
    {7.0, 7.0},
    {7.0, 7.0}
  };

  status = func(3, 2, A, Q, R);
  TEST_ASSERT(status == NUMERICAL_STATUS_NUMERICAL_FAILURE);

  A[0][0] = 1.0;
  A[1][0] = 2.0;
  A[2][0] = 3.0;

  status = func(3, 2, A, Q, R);
  TEST_ASSERT(status == NUMERICAL_STATUS_NUMERICAL_FAILURE);

  A[0][1] = 2.0;
  A[1][1] = 4.0;
  A[2][1] = 6.0;

  status = func(3, 2, A, Q, R);
  TEST_ASSERT(status == NUMERICAL_STATUS_NUMERICAL_FAILURE);

  TEST_ASSERT_ARRAY_EQUAL(&Q[0][0], &expected_Q[0][0], 6);
  TEST_ASSERT_ARRAY_EQUAL(&R[0][0], &expected_R[0][0], 4);
}



int main(int argc, char **argv) {
  TEST_START();

  algorithm = "qr";
  test_correctness_decomposition(qr_decomposition);
  test_invalid_arguments_decomposition(qr_decomposition);
  test_numerical_failure_decomposition(qr_decomposition);

  TEST_END();
}
