#define TEST_NAME "test_lu.c"
#include "test_utils.h"

#include <math.h>
#include <float.h>
#include <stdint.h>

#include "lu.h"

typedef numerical_status (*funcptr_decomposition)(size_t, const double (*)[], double (*)[], double (*)[], size_t *);
typedef numerical_status (*funcptr_solver)(size_t, const double (*)[], const double *, double *);



TestStats stats = {0, 0};
char *algorithm;



static void test_correctness_decomposition(funcptr_decomposition func) {
  numerical_status status;

  {
    double A[3][3] = {
      {4.0, 2.0, 1.0},
      {2.0, 5.0, 3.0},
      {1.0, 3.0, 6.0}
    };
    double L[3][3] = {
      {0.0, 0.0, 0.0},
      {0.0, 0.0, 0.0},
      {0.0, 0.0, 0.0}
    };
    double U[3][3] = {
      {0.0, 0.0, 0.0},
      {0.0, 0.0, 0.0},
      {0.0, 0.0, 0.0}
    };
    size_t perm[3] = {0, 0, 0};

    double expected_L[3][3] = {
      {1.0, 0.0,   0.0},
      {0.5, 1.0,   0.0},
      {0.25, 0.625, 1.0}
    };
    double expected_U[3][3] = {
      {4.0, 2.0, 1.0},
      {0.0, 4.0, 2.5},
      {0.0, 0.0, 4.1875}
    };
    size_t expected_perm[3] = {0, 1, 2};

    status = func(3, A, L, U, perm);
    TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);
    TEST_ASSERT_ARRAY_NEARLY_EQUAL(&L[0][0], &expected_L[0][0], 9);
    TEST_ASSERT_ARRAY_NEARLY_EQUAL(&U[0][0], &expected_U[0][0], 9);
    for (size_t i = 0; i < 3; i++) {
      TEST_ASSERT(perm[i] == expected_perm[i]);
    }
  }

  {
    double A[3][3] = {
      {1.0,  2.0,  1.0},
      {4.0,  5.0,  6.0},
      {2.0,  1.0,  3.0}
    };
    double L[3][3] = {
      {0.0, 0.0, 0.0},
      {0.0, 0.0, 0.0},
      {0.0, 0.0, 0.0}
    };
    double U[3][3] = {
      {0.0, 0.0, 0.0},
      {0.0, 0.0, 0.0},
      {0.0, 0.0, 0.0}
    };
    size_t perm[3] = {0, 0, 0};

    double expected_L[3][3] = {
      {1.0,  0.0, 0.0},
      {0.5,  1.0, 0.0},
      {0.25, -0.5, 1.0}
    };
    double expected_U[3][3] = {
      {4.0,  5.0,  6.0},
      {0.0, -1.5,  0.0},
      {0.0,  0.0, -0.5}
    };
    size_t expected_perm[3] = {1, 2, 0};

    status = func(3, A, L, U, perm);
    TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);
    TEST_ASSERT_ARRAY_NEARLY_EQUAL(&L[0][0], &expected_L[0][0], 9);
    TEST_ASSERT_ARRAY_NEARLY_EQUAL(&U[0][0], &expected_U[0][0], 9);
    for (size_t i = 0; i < 3; i++) {
      TEST_ASSERT(perm[i] == expected_perm[i]);
    }
  }
}



static void test_invalid_arguments_decomposition(funcptr_decomposition func) {
  double A[3][3] = {
    {4.0, 2.0, 1.0},
    {2.0, 5.0, 3.0},
    {1.0, 3.0, 6.0}
  };
  double L[3][3] = {
    {1.0, 0.0,   0.0},
    {0.5, 1.0,   0.0},
    {0.25, 0.625, 1.0}
  };
  double U[3][3] = {
    {4.0, 2.0, 1.0},
    {0.0, 4.0, 2.5},
    {0.0, 0.0, 4.1875}
  };
  size_t perm[3] = {3, 3, 5};

  double expected_L[3][3] = {
    {1.0, 0.0,   0.0},
    {0.5, 1.0,   0.0},
    {0.25, 0.625, 1.0}
  };
  double expected_U[3][3] = {
    {4.0, 2.0, 1.0},
    {0.0, 4.0, 2.5},
    {0.0, 0.0, 4.1875}
  };
  size_t expected_perm[3] = {3, 3, 5};

  numerical_status status;

  status = func(0, A, L, U, perm);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(3, NULL, L, U, perm);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(3, A, NULL, U, perm);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(3, A, L, NULL, perm);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(3, A, L, U, NULL);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  A[0][0] = NAN;
  status = func(3, A, L, U, perm);
  TEST_ASSERT(status == NUMERICAL_STATUS_NONFINITE_ARGUMENT);

  A[0][0] = INFINITY;
  status = func(3, A, L, U, perm);
  TEST_ASSERT(status == NUMERICAL_STATUS_NONFINITE_ARGUMENT);

  A[0][0] = -INFINITY;
  status = func(3, A, L, U, perm);
  TEST_ASSERT(status == NUMERICAL_STATUS_NONFINITE_ARGUMENT);
  
  TEST_ASSERT_ARRAY_EQUAL(&L[0][0], &expected_L[0][0], 9);
  TEST_ASSERT_ARRAY_EQUAL(&U[0][0], &expected_U[0][0], 9);
  for (size_t i = 0; i < 3; i++) {
    TEST_ASSERT(perm[i] == expected_perm[i]);
  }
}



static void test_numerical_failure_decomposition(funcptr_decomposition func) {
  numerical_status status;

  double A[2][2] = {
    {0.0, 0.0},
    {0.0, 0.0}
  };
  double L[2][2] = {
    {5.0, 5.0},
    {0.0, 0.0}
  };
  double U[2][2] = {
    {7.0, 7.0},
    {0.0, 0.0}
  };
  size_t perm[2] = {9, 9};

  double expected_L[2][2] = {
    {5.0, 5.0},
    {0.0, 0.0}
  };
  double expected_U[2][2] = {
    {7.0, 7.0},
    {0.0, 0.0}
  };
  size_t expected_perm[2] = {9, 9};

  status = func(2, A, L, U, perm);
  TEST_ASSERT(status == NUMERICAL_STATUS_NUMERICAL_FAILURE);

  A[0][0] = 1.0;
  A[1][0] = 1.0;

  status = func(2, A, L, U, perm);
  TEST_ASSERT(status == NUMERICAL_STATUS_NUMERICAL_FAILURE);

  A[1][0] = 0.0;
  A[0][1] = 1.0;

  status = func(2, A, L, U, perm);
  TEST_ASSERT(status == NUMERICAL_STATUS_NUMERICAL_FAILURE);

  A[1][1] = DBL_MAX;
  A[0][1] = DBL_MAX;

  status = func(2, A, L, U, perm);
  TEST_ASSERT(status == NUMERICAL_STATUS_NUMERICAL_FAILURE);

  TEST_ASSERT_ARRAY_EQUAL(&L[0][0], &expected_L[0][0], 4);
  TEST_ASSERT_ARRAY_EQUAL(&U[0][0], &expected_U[0][0], 4);
  for (size_t i = 0; i < 2; i++) {
    TEST_ASSERT(perm[i] == expected_perm[i]);
  }
}



static void test_correctness_solver(funcptr_solver func) {
  numerical_status status;

  {
    double A[3][3] = {
      {4.0, 2.0, 1.0},
      {2.0, 5.0, 3.0},
      {1.0, 3.0, 6.0}
    };
    double b[3] = {11.0, 21.0, 25.0};
    double x[3] = {0.0, 0.0, 0.0};

    double expected_x[3] = {1.0, 2.0, 3.0};

    status = func(3, A, b, x);
    TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);
    TEST_ASSERT_ARRAY_NEARLY_EQUAL(x, expected_x, 3);
  }

  {
    double A[3][3] = {
      {1.0, 2.0, 1.0},
      {4.0, 5.0, 6.0},
      {2.0, 1.0, 3.0}
    };
    double b[3] = {8.0, 32.0, 13.0};
    double x[3] = {0.0, 0.0, 0.0};

    double expected_x[3] = {1.0, 2.0, 3.0};

    status = func(3, A, b, x);
    TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);
    TEST_ASSERT_ARRAY_NEARLY_EQUAL(x, expected_x, 3);
  }
}



static void test_invalid_arguments_solver(funcptr_solver func) {
  numerical_status status;

  double A[3][3] = {
    {4.0, 2.0, 1.0},
    {2.0, 5.0, 3.0},
    {1.0, 3.0, 6.0}
  };
  double b[3] = {2.0, 2.0, 2.0};
  double x[3] = {5.0, 5.0, 5.0};

  double expected_x[3] = {5.0, 5.0, 5.0};

  status = func(0, A, b, x);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(3, NULL, b, x);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(3, A, NULL, x);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(3, A, b, NULL);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  A[0][0] = NAN;
  status = func(3, A, b, x);
  TEST_ASSERT(status == NUMERICAL_STATUS_NONFINITE_ARGUMENT);

  A[0][0] = INFINITY;
  status = func(3, A, b, x);
  TEST_ASSERT(status == NUMERICAL_STATUS_NONFINITE_ARGUMENT);

  A[0][0] = -INFINITY;
  status = func(3, A, b, x);
  TEST_ASSERT(status == NUMERICAL_STATUS_NONFINITE_ARGUMENT);

  b[0] = NAN;
  status = func(3, A, b, x);
  TEST_ASSERT(status == NUMERICAL_STATUS_NONFINITE_ARGUMENT);

  b[0] = INFINITY;
  status = func(3, A, b, x);
  TEST_ASSERT(status == NUMERICAL_STATUS_NONFINITE_ARGUMENT);

  b[0] = -INFINITY;
  status = func(3, A, b, x);
  TEST_ASSERT(status == NUMERICAL_STATUS_NONFINITE_ARGUMENT);

  TEST_ASSERT_ARRAY_EQUAL(x, expected_x, 3);
}



static void test_numerical_failure_solver(funcptr_solver func) {
  numerical_status status;

  double A[2][2] = {
    {0.0, 0.0},
    {0.0, 0.0}
  };
  
  double b[2] = {2.0, 2.0};
  double x[2] = {5.0, 5.0};

  double expected_x[2] = {5.0, 5.0};

  status = func(2, A, b, x);
  TEST_ASSERT(status == NUMERICAL_STATUS_NUMERICAL_FAILURE);

  A[0][0] = 1.0;
  A[1][0] = 1.0;

  status = func(2, A, b, x);
  TEST_ASSERT(status == NUMERICAL_STATUS_NUMERICAL_FAILURE);

  A[1][0] = 0.0;
  A[0][1] = 1.0;

  status = func(2, A, b, x);
  TEST_ASSERT(status == NUMERICAL_STATUS_NUMERICAL_FAILURE);

  A[1][1] = DBL_MAX;
  A[0][1] = DBL_MAX;

  status = func(2, A, b, x);
  TEST_ASSERT(status == NUMERICAL_STATUS_NUMERICAL_FAILURE);

  TEST_ASSERT_ARRAY_EQUAL(x, expected_x, 2);
}



int main(int argc, char **argv) {
  TEST_START();

  algorithm = "lu";
  test_correctness_decomposition(lu_decomposition);
  test_invalid_arguments_decomposition(lu_decomposition);
  test_numerical_failure_decomposition(lu_decomposition);

  test_correctness_solver(lu_solver);
  test_invalid_arguments_solver(lu_solver);
  test_numerical_failure_solver(lu_solver);

  TEST_END();
}
