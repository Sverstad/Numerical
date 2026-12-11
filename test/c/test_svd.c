#define TEST_NAME "test_svd.c"
#include "test_utils.h"

#include <math.h>
#include <float.h>
#include <stdint.h>

#include "svd.h"

typedef numerical_status (*funcptr)(
  size_t n,
  size_t,
  size_t,
  const double (*)[],
  double (*)[],
  double *,
  double (*)[],
  unsigned
);



TestStats stats = {0, 0};
char *algorithm;



static void test_correctness_decomposition(funcptr func) {
  numerical_status status;

  {
    double A[3][2] = {
      {3.0, 0.0},
      {0.0, 2.0},
      {0.0, 0.0}
    };
    double U[3][2] = {{0.0}};
    double sigma[2] = {0.0, 0.0};
    double V[2][2] = {{0.0}};

    double expected_U[3][2] = {
      {1.0, 0.0},
      {0.0, 1.0},
      {0.0, 0.0}
    };
    double expected_sigma[2] = {3.0, 2.0};
    double expected_V[2][2] = {
      {1.0, 0.0},
      {0.0, 1.0}
    };

    status = func(3, 2, 2, A, U, sigma, V, 100);
    TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);

    TEST_ASSERT_ARRAY_NEARLY_EQUAL(&U[0][0], &expected_U[0][0], 6);
    TEST_ASSERT_ARRAY_NEARLY_EQUAL(sigma, expected_sigma, 2);
    TEST_ASSERT_ARRAY_NEARLY_EQUAL(&V[0][0], &expected_V[0][0], 4);
  }

  {
    double A[2][3] = {
      {3.0, 0.0, 0.0},
      {0.0, 2.0, 0.0}
    };
    double U[2][2] = {{0.0}};
    double sigma[2] = {0.0, 0.0};
    double V[3][2] = {{0.0}};

    double expected_U[2][2] = {
      {1.0, 0.0},
      {0.0, 1.0}
    };
    double expected_sigma[2] = {3.0, 2.0};
    double expected_V[3][2] = {
      {1.0, 0.0},
      {0.0, 1.0},
      {0.0, 0.0}
    };

    status = func(2, 3, 2, A, U, sigma, V, 100);
    TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);

    TEST_ASSERT_ARRAY_NEARLY_EQUAL(&U[0][0], &expected_U[0][0], 4);
    TEST_ASSERT_ARRAY_NEARLY_EQUAL(sigma, expected_sigma, 2);
    TEST_ASSERT_ARRAY_NEARLY_EQUAL(&V[0][0], &expected_V[0][0], 6);
  }

  {
    double A[2][2] = {
      {1.0, 2.0},
      {3.0, 4.0}
    };

    double U[2][2] = {{0.0}};
    double sigma[2] = {0.0, 0.0};
    double V[2][2] = {{0.0}};

    status = func(2, 2, 2, A, U, sigma, V, 100);

    TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);

    TEST_ASSERT_NEAR(sigma[0], 5.464985704219043);
    TEST_ASSERT_NEAR(sigma[1], 0.365966190626258);

    TEST_ASSERT(sigma[0] >= sigma[1]);
    TEST_ASSERT(sigma[1] >= 0.0);

    TEST_ASSERT_NEAR(
      U[0][0] * U[0][0] + U[1][0] * U[1][0], 1.0
    );
    TEST_ASSERT_NEAR(
      U[0][1] * U[0][1] + U[1][1] * U[1][1], 1.0
    );
    TEST_ASSERT_NEAR(
      U[0][0] * U[0][1] + U[1][0] * U[1][1], 0.0
    );

    TEST_ASSERT_NEAR(
      V[0][0] * V[0][0] + V[1][0] * V[1][0], 1.0
    );
    TEST_ASSERT_NEAR(
      V[0][1] * V[0][1] + V[1][1] * V[1][1], 1.0
    );
    TEST_ASSERT_NEAR(
      V[0][0] * V[0][1] + V[1][0] * V[1][1], 0.0
    );

    for (size_t i = 0; i < 2; i++) {
      for (size_t j = 0; j < 2; j++) {
        double reconstructed = 0.0;

        for (size_t k = 0; k < 2; k++) {
          reconstructed += U[i][k] * sigma[k] * V[j][k];
        }

        TEST_ASSERT_NEAR(reconstructed, A[i][j]);
      }
    }
  }
}



static void test_invalid_arguments_decomposition(funcptr func) {
  numerical_status status;

  double A[3][2] = {
    {3.0, 0.0},
    {0.0, 2.0},
    {0.0, 0.0}
  };
  double U[3][2] = {
    {5.0, 5.0},
    {5.0, 5.0},
    {5.0, 5.0}
  };
  double sigma[2] = {7.0, 7.0};
  double V[2][2] = {
    {9.0, 9.0},
    {9.0, 9.0}
  };

  double expected_U[3][2] = {
    {5.0, 5.0},
    {5.0, 5.0},
    {5.0, 5.0}
  };
  double expected_sigma[2] = {7.0, 7.0};
  double expected_V[2][2] = {
    {9.0, 9.0},
    {9.0, 9.0}
  };

  status = func(0, 2, 2, A, U, sigma, V, 100);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(3, 0, 2, A, U, sigma, V, 100);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(3, 2, 0, A, U, sigma, V, 100);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(3, 2, 1, A, U, sigma, V, 100);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(3, 2, 3, A, U, sigma, V, 100);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(3, 2, 2, NULL, U, sigma, V, 100);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(3, 2, 2, A, NULL, sigma, V, 100);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(3, 2, 2, A, U, NULL, V, 100);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(3, 2, 2, A, U, sigma, NULL, 100);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  A[0][0] = NAN;
  status = func(3, 2, 2, A, U, sigma, V, 100);
  TEST_ASSERT(status == NUMERICAL_STATUS_NONFINITE_ARGUMENT);

  A[0][0] = INFINITY;
  status = func(3, 2, 2, A, U, sigma, V, 100);
  TEST_ASSERT(status == NUMERICAL_STATUS_NONFINITE_ARGUMENT);

  A[0][0] = -INFINITY;
  status = func(3, 2, 2, A, U, sigma, V, 100);
  TEST_ASSERT(status == NUMERICAL_STATUS_NONFINITE_ARGUMENT);

  TEST_ASSERT_ARRAY_EQUAL(&U[0][0], &expected_U[0][0], 6);
  TEST_ASSERT_ARRAY_EQUAL(sigma, expected_sigma, 2);
  TEST_ASSERT_ARRAY_EQUAL(&V[0][0], &expected_V[0][0], 4);
}



static void test_numerical_failure_decomposition(funcptr func) {
  numerical_status status;

  double A[3][2] = {
    {DBL_MAX, 0.0},
    {DBL_MAX, 0.0},
    {0.0, DBL_MAX}
  };
  double U[3][2] = {
    {5.0, 5.0},
    {5.0, 5.0},
    {5.0, 5.0}
  };
  double sigma[2] = {7.0, 7.0};
  double V[2][2] = {
    {9.0, 9.0},
    {9.0, 9.0}
  };

  double expected_U[3][2] = {
    {5.0, 5.0},
    {5.0, 5.0},
    {5.0, 5.0}
  };
  double expected_sigma[2] = {7.0, 7.0};
  double expected_V[2][2] = {
    {9.0, 9.0},
    {9.0, 9.0}
  };

  status = func(3, 2, 2, A, U, sigma, V, 100);
  TEST_ASSERT(status == NUMERICAL_STATUS_NUMERICAL_FAILURE);

  TEST_ASSERT_ARRAY_EQUAL(&U[0][0], &expected_U[0][0], 6);
  TEST_ASSERT_ARRAY_EQUAL(sigma, expected_sigma, 2);
  TEST_ASSERT_ARRAY_EQUAL(&V[0][0], &expected_V[0][0], 4);
}



int main(int argc, char **argv) {
  TEST_START();

  algorithm = "svd";
  test_correctness_decomposition(sv_decomposition);
  test_invalid_arguments_decomposition(sv_decomposition);
  test_numerical_failure_decomposition(sv_decomposition);

  TEST_END();
}
