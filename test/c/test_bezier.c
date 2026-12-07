#include <stdio.h>
#include <math.h>
#include <stdint.h>
#include <string.h>

#define TEST_NAME "test_bezier.c"

#include "test_utils.h"
#include "bezier.h"

typedef numerical_status (*funcptr2D)(const double (*)[8], const size_t, const size_t, double *, double *);
typedef numerical_status (*funcptr3D)(const double (*)[12], const size_t, const size_t, double *, double *, double *);


TestStats stats = {0, 0};
char *algorithm;



static void test_correctness_2D(funcptr2D func){
  const double matrix[1][8] = {
    {0, 0, 1, 2, 2, 2, 3, 0}
  };

  double xp[100];
  double yp[100];

  numerical_status status = func(
    matrix, 1, 100, xp, yp
  );

  TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);

  for (size_t i = 0; i < 100; i++) {
    double t = (double)i / 99.0;

    TEST_ASSERT_NEAR(
      xp[i],
      pow(1 - t, 3) * matrix[0][0] + 3 * pow(1 - t, 2) * t * matrix[0][2] +
      3 * pow(1 - t, 1) * t*t * matrix[0][4] + t*t*t * matrix[0][6]
    );
    
    TEST_ASSERT_NEAR(
      yp[i],
      pow(1 - t, 3) * matrix[0][1] + 3 * pow(1 - t, 2) * t * matrix[0][3] +
      3 * pow(1 - t, 1) * t*t * matrix[0][5] + t*t*t * matrix[0][7]
    );
  }
}



static void test_symmetry_2D(funcptr2D func) {
  const double matrix1[1][8] = {
    {0, 0, 1, 2, 2, 2, 3, 0}
  };
  const double matrix2[1][8] = {
    {3, 0, 2, 2, 1, 2, 0, 0}
  };

  double xp1[100];
  double yp1[100];
  double xp2[100];
  double yp2[100];

  numerical_status status;

  status = func(
    matrix1, 1, 100, xp1, yp1
  );
  TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);

  status = func(
    matrix2, 1, 100, xp2, yp2
  );
  TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);

  for (size_t i = 0; i < 100; i++) {
    TEST_ASSERT_NEAR(xp1[i], xp2[99 - i]);
    TEST_ASSERT_NEAR(yp1[i], yp2[99 - i]);
  }
}



static void test_samples2_2D(funcptr2D func) {
  const double matrix[1][8] = {
    {0, 0, 1, 2, 2, 2, 3, 0}
  };

  double xp[2];
  double yp[2];

  numerical_status status = func(
    matrix, 1, 2, xp, yp
  );

  TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);

  TEST_ASSERT_NEAR(xp[0], 0.0);
  TEST_ASSERT_NEAR(yp[0], 0.0);

  TEST_ASSERT_NEAR(xp[1], 3.0);
  TEST_ASSERT_NEAR(yp[1], 0.0);
}


static void test_invalid_arguments_2D(funcptr2D func) {
  
  const double matrix[1][8] = {
    {0, 0, 1, 2, 2, 2, 3, 0}
  };

  double xp[3] = {10, 10, 10};
  double yp[3] = {20, 20, 20};

  const double expected_x[3] = {10, 10, 10};
  const double expected_y[3] = {20, 20, 20};

  numerical_status status;

  status = func(NULL, 1, 3, xp, yp);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(matrix, 0, 3, xp, yp);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(matrix, 1, 1, xp, yp);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(matrix, 1, 3, NULL, yp);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(matrix, 1, 3, xp, NULL);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  TEST_ASSERT_ARRAY_EQUAL(xp, expected_x, 3);
  TEST_ASSERT_ARRAY_EQUAL(yp, expected_y, 3);
}



static void test_overflow_2D(funcptr2D func) {
  const double matrix[1][8] = {
    {0, 0, 1, 2, 2, 2, 3, 0}
  };

  double xp[3] = {10, 10, 10};
  double yp[3] = {20, 20, 20};

  const double expected_x[3] = {10, 10, 10};
  const double expected_y[3] = {20, 20, 20};

  numerical_status status;

  status = func(matrix, 1, SIZE_MAX, xp, yp);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  TEST_ASSERT_ARRAY_EQUAL(xp, expected_x, 3);
  TEST_ASSERT_ARRAY_EQUAL(yp, expected_y, 3);
}


static void test_same_controlpoint_2D(funcptr2D func) {
  const double matrix[1][8] = {
    {2, 3, 2, 3, 2, 3, 2, 3}
  };

  double xp[100];
  double yp[100];

  numerical_status status = func(
    matrix, 1, 100, xp, yp
  );

  TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);

  for (size_t i = 0; i < 100; i++) {
    TEST_ASSERT_NEAR(xp[i], 2);
    TEST_ASSERT_NEAR(yp[i], 3);
  }
}



static void test_straight_line_2D(funcptr2D func) {
  const double matrix[1][8] = {
    {0, 0, 1, 1, 2, 2, 3, 3}
  };

  double xp[100];
  double yp[100];

  numerical_status status = func(matrix, 1, 100, xp, yp);

  TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);

  for (size_t i = 0; i < 100; i++) {
    TEST_ASSERT_NEAR(xp[i], yp[i]);
  }
}



static void test_correctness_3D(funcptr3D func){
  const double matrix[1][12] = {
    {0, 0, 0, 1, 2, 3, 2, 2, 3, 3, 0, 0}
  };

  double xp[100];
  double yp[100];
  double zp[100];

  numerical_status status = func(
    matrix, 1, 100, xp, yp, zp
  );

  TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);

  for (size_t i = 0; i < 100; i++) {
    double t = (double)i / 99.0;

    TEST_ASSERT_NEAR(
      xp[i],
      pow(1 - t, 3) * matrix[0][0] + 3 * pow(1 - t, 2) * t * matrix[0][3] +
      3 * pow(1 - t, 1) * t*t * matrix[0][6] + t*t*t * matrix[0][9]
    );
    
    TEST_ASSERT_NEAR(
      yp[i],
      pow(1 - t, 3) * matrix[0][1] + 3 * pow(1 - t, 2) * t * matrix[0][4] +
      3 * pow(1 - t, 1) * t*t * matrix[0][7] + t*t*t * matrix[0][10]
    );

    TEST_ASSERT_NEAR(
      zp[i],
      pow(1 - t, 3) * matrix[0][2] + 3 * pow(1 - t, 2) * t * matrix[0][5] +
      3 * pow(1 - t, 1) * t*t * matrix[0][8] + t*t*t * matrix[0][11]
    );
  }
}



static void test_symmetry_3D(funcptr3D func) {
  const double matrix1[1][12] = {
    {0, 0, 0, 1, 2, 3, 2, 2, 3, 3, 0, 0}
  };
  const double matrix2[1][12] = {
    {3, 0, 0, 2, 2, 3, 1, 2, 3, 0, 0, 0}
  };

  double xp1[100];
  double yp1[100];
  double zp1[100];
  double xp2[100];
  double yp2[100];
  double zp2[100];

  numerical_status status;

  status = func(
    matrix1, 1, 100, xp1, yp1, zp1
  );
  TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);

  status = func(
    matrix2, 1, 100, xp2, yp2, zp2
  );
  TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);

  for (size_t i = 0; i < 100; i++) {
    TEST_ASSERT_NEAR(xp1[i], xp2[99 - i]);
    TEST_ASSERT_NEAR(yp1[i], yp2[99 - i]);
    TEST_ASSERT_NEAR(zp1[i], zp2[99 - i]);
  }
}



static void test_samples2_3D(funcptr3D func) {
  const double matrix[1][12] = {
    {0, 0, 0, 1, 2, 3, 2, 2, 3, 3, 0, 0}
  };

  double xp[2];
  double yp[2];
  double zp[2];

  numerical_status status = func(
    matrix, 1, 2, xp, yp, zp
  );

  TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);

  TEST_ASSERT_NEAR(xp[0], 0.0);
  TEST_ASSERT_NEAR(yp[0], 0.0);
  TEST_ASSERT_NEAR(zp[0], 0.0);

  TEST_ASSERT_NEAR(xp[1], 3.0);
  TEST_ASSERT_NEAR(yp[1], 0.0);
  TEST_ASSERT_NEAR(zp[1], 0.0);
}


static void test_invalid_arguments_3D(funcptr3D func) {
  const double matrix[1][12] = {
    {0, 0, 0, 1, 2, 3, 2, 2, 3, 3, 0, 0}
  };

  double xp[3] = {10, 10, 10};
  double yp[3] = {20, 20, 20};
  double zp[3] = {30, 30, 30};

  const double expected_x[3] = {10, 10, 10};
  const double expected_y[3] = {20, 20, 20};
  const double expected_z[3] = {30, 30, 30};

  numerical_status status;

  status = func(NULL, 1, 3, xp, yp, zp);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(matrix, 0, 3, xp, yp, zp);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(matrix, 1, 1, xp, yp, zp);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(matrix, 1, 3, NULL, yp, zp);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(matrix, 1, 3, xp, NULL, zp);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  status = func(matrix, 1, 3, xp, yp, NULL);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  TEST_ASSERT_ARRAY_EQUAL(xp, expected_x, 3);
  TEST_ASSERT_ARRAY_EQUAL(yp, expected_y, 3);
  TEST_ASSERT_ARRAY_EQUAL(zp, expected_z, 3);
}



static void test_overflow_3D(funcptr3D func) {
  const double matrix[1][12] = {
    {0, 0, 0, 1, 2, 3, 2, 2, 3, 3, 0, 0}
  };

  double xp[3] = {10, 10, 10};
  double yp[3] = {20, 20, 20};
  double zp[3] = {30, 30, 30};

  const double expected_x[3] = {10, 10, 10};
  const double expected_y[3] = {20, 20, 20};
  const double expected_z[3] = {30, 30, 30};

  numerical_status status;

  status = func(matrix, 1, SIZE_MAX, xp, yp, zp);
  TEST_ASSERT(status == NUMERICAL_STATUS_INVALID_ARGUMENT);

  TEST_ASSERT_ARRAY_EQUAL(xp, expected_x, 3);
  TEST_ASSERT_ARRAY_EQUAL(yp, expected_y, 3);
  TEST_ASSERT_ARRAY_EQUAL(zp, expected_z, 3);
}



static void test_same_controlpoint_3D(funcptr3D func) {
  const double matrix[1][12] = {
    {2, 3, 4, 2, 3, 4, 2, 3, 4, 2, 3, 4}
  };

  double xp[100];
  double yp[100];
  double zp[100];

  numerical_status status = func(
    matrix, 1, 100, xp, yp, zp
  );

  TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);

  for (size_t i = 0; i < 100; i++) {
    TEST_ASSERT_NEAR(xp[i], 2);
    TEST_ASSERT_NEAR(yp[i], 3);
    TEST_ASSERT_NEAR(zp[i], 4);
  }
}



static void test_straight_line_3D(funcptr3D func) {
  const double matrix[1][12] = {
    {0, 0, 0, 1, 1, 1, 2, 2, 2, 3, 3, 3}
  };

  double xp[100];
  double yp[100];
  double zp[100];

  numerical_status status = func(matrix, 1, 100, xp, yp, zp);

  TEST_ASSERT(status == NUMERICAL_STATUS_SUCCESS);

  for (size_t i = 0; i < 100; i++) {
    TEST_ASSERT_NEAR(xp[i], yp[i]);
    TEST_ASSERT_NEAR(xp[i], zp[i]);
  }
}



int main(int argc, char **argv) {
  bool show_stats = false;

  if (argc > 1 && strcmp(argv[1], "--stats") == 0) {
    show_stats = true;
  }

  algorithm = "bernstein";
  test_correctness_2D(bernstein);
  test_symmetry_2D(bernstein);
  test_samples2_2D(bernstein);
  test_invalid_arguments_2D(bernstein);
  test_overflow_2D(bernstein);
  test_same_controlpoint_2D(bernstein);
  test_straight_line_2D(bernstein);

  algorithm = "de_casteljau";
  test_correctness_2D(de_casteljau);
  test_symmetry_2D(de_casteljau);
  test_samples2_2D(de_casteljau);
  test_invalid_arguments_2D(de_casteljau);
  test_overflow_2D(de_casteljau);
  test_same_controlpoint_2D(de_casteljau);
  test_straight_line_2D(de_casteljau);

  algorithm = "space_bernstein";
  test_correctness_3D(space_bernstein);
  test_symmetry_3D(space_bernstein);
  test_samples2_3D(space_bernstein);
  test_invalid_arguments_3D(space_bernstein);
  test_overflow_3D(space_bernstein);
  test_same_controlpoint_3D(space_bernstein);
  test_straight_line_3D(space_bernstein);

  algorithm = "space_de_casteljau";
  test_correctness_3D(space_de_casteljau);
  test_symmetry_3D(space_de_casteljau);
  test_samples2_3D(space_de_casteljau);
  test_invalid_arguments_3D(space_de_casteljau);
  test_overflow_3D(space_de_casteljau);
  test_same_controlpoint_3D(space_de_casteljau);
  test_straight_line_3D(space_de_casteljau);

  if (show_stats) {
    printf("[STATS] %d %d\n", stats.total, stats.failed);
  }

  if (stats.failed > 0) {
    return EXIT_FAILURE;
  }

  printf("[PASS] %s\n", TEST_NAME);
  return EXIT_SUCCESS;
}
