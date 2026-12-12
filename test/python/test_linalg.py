import numpy as np
import pytest

import numerical



@pytest.mark.parametrize("method", ["lu", "qr", "svd"])
def test_least_squares_call(method):
  A = np.array([
    [1.0, 2.0],
    [3.0, 4.0],
    [5.0, 6.0],
  ])

  b = np.array([1.0, 2.0, 3.0])

  result = numerical.least_squares(A, b, method)

  assert isinstance(result, np.ndarray)
  assert result.shape == (2,)
  assert result.dtype == np.float64


def test_least_squares_default_method():
  A = [[1.0, 2.0], [3.0, 4.0], [5.0, 6.0]]
  b = [1.0, 2.0, 3.0]

  result = numerical.least_squares(A, b)

  assert isinstance(result, np.ndarray)


def test_least_squares_method_is_case_insensitive():
  A = [[1.0, 2.0], [3.0, 4.0], [5.0, 6.0]]
  b = [1.0, 2.0, 3.0]

  result = numerical.least_squares(A, b, "QR")

  assert isinstance(result, np.ndarray)


def test_least_squares_accepts_numpy_arrays():
  A = np.array([
    [1.0, 2.0],
    [3.0, 4.0],
    [5.0, 6.0],
  ])

  b = np.array([1.0, 2.0, 3.0])

  result = numerical.least_squares(A, b)

  assert isinstance(result, np.ndarray)


def test_least_squares_invalid_method_type():
  with pytest.raises(TypeError):
    numerical.least_squares(
      [[1.0, 2.0], [3.0, 4.0]],
      [1.0, 2.0],
      123
    )


def test_least_squares_invalid_method():
  with pytest.raises(ValueError):
    numerical.least_squares(
      [[1.0, 2.0], [3.0, 4.0]],
      [1.0, 2.0],
      "invalid"
    )


def test_least_squares_empty_columns():
  with pytest.raises(ValueError):
    numerical.least_squares(
      np.empty((3, 0)),
      [1.0, 2.0, 3.0]
    )


def test_least_squares_underdetermined_matrix():
  with pytest.raises(ValueError):
    numerical.least_squares(
      [[1.0, 2.0, 3.0], [4.0, 5.0, 6.0]],
      [1.0, 2.0]
    )


def test_least_squares_mismatched_vector_size():
  with pytest.raises(ValueError):
    numerical.least_squares(
      [[1.0, 2.0], [3.0, 4.0], [5.0, 6.0]],
      [1.0, 2.0]
    )



@pytest.mark.parametrize(
  "shape",
  [
    (3, 2),
    (2, 3),
    (3, 3),
  ]
)
def test_svd_call(shape):
  A = np.ones(shape)

  U, sigma, V = numerical.svd(A)

  n, m = shape
  r = min(n, m)

  assert isinstance(U, np.ndarray)
  assert isinstance(sigma, np.ndarray)
  assert isinstance(V, np.ndarray)

  assert U.shape == (n, r)
  assert sigma.shape == (r,)
  assert V.shape == (m, r)

  assert U.dtype == np.float64
  assert sigma.dtype == np.float64
  assert V.dtype == np.float64


def test_svd_default_max_sweeps():
  result = numerical.svd(np.eye(3))

  assert len(result) == 3


def test_svd_accepts_numpy_max_sweeps():
  result = numerical.svd(
    np.eye(3),
    np.int64(50)
  )

  assert len(result) == 3


def test_svd_empty_matrix():
  with pytest.raises(ValueError):
    numerical.svd(np.empty((0, 3)))


def test_svd_empty_columns():
  with pytest.raises(ValueError):
    numerical.svd(np.empty((3, 0)))


@pytest.mark.parametrize(
  "max_sweeps",
  [
    True,
    False,
    10.0,
    "10",
    None,
  ]
)
def test_svd_invalid_max_sweeps_type(max_sweeps):
  with pytest.raises(TypeError):
    numerical.svd(np.eye(3), max_sweeps)


@pytest.mark.parametrize(
  "max_sweeps",
  [
    0,
    -1,
    2**32,
  ]
)
def test_svd_invalid_max_sweeps_value(max_sweeps):
  with pytest.raises(ValueError):
    numerical.svd(np.eye(3), max_sweeps)



@pytest.mark.parametrize(
  "shape",
  [
    (3, 2),
    (3, 3),
    (5, 2),
  ]
)
def test_qr_call(shape):
  n, m = shape
  A = np.vander(
    np.arange(1, n + 1, dtype=np.float64),
    N=m,
    increasing=True
  )

  Q, R = numerical.qr(A)

  assert isinstance(Q, np.ndarray)
  assert isinstance(R, np.ndarray)

  assert Q.shape == (n, m)
  assert R.shape == (m, m)

  assert Q.dtype == np.float64
  assert R.dtype == np.float64


def test_qr_empty_rows():
  with pytest.raises(ValueError):
    numerical.qr(np.empty((0, 3)))


def test_qr_empty_columns():
  with pytest.raises(ValueError):
    numerical.qr(np.empty((3, 0)))


def test_qr_underdetermined_matrix():
  with pytest.raises(ValueError):
    numerical.qr(np.ones((2, 3)))



@pytest.mark.parametrize("n", [1, 2, 3, 5])
def test_lu_call(n):
  A = np.eye(n)

  L, U, perm = numerical.lu(A)

  assert isinstance(L, np.ndarray)
  assert isinstance(U, np.ndarray)
  assert isinstance(perm, np.ndarray)

  assert L.shape == (n, n)
  assert U.shape == (n, n)
  assert perm.shape == (n,)

  assert L.dtype == np.float64
  assert U.dtype == np.float64
  assert perm.dtype == np.uintp


def test_lu_empty_matrix():
  with pytest.raises(ValueError):
    numerical.lu(np.empty((0, 0)))


@pytest.mark.parametrize(
  "shape",
  [
    (2, 3),
    (3, 2),
    (2, 4),
  ]
)
def test_lu_non_square_matrix(shape):
  with pytest.raises(ValueError):
    numerical.lu(np.ones(shape))



@pytest.mark.parametrize("n", [1, 2, 3, 5])
def test_lu_solver_call(n):
  A = np.eye(n)
  b = np.ones(n)

  result = numerical.lu_solver(A, b)

  assert isinstance(result, np.ndarray)
  assert result.shape == (n,)
  assert result.dtype == np.float64


def test_lu_solver_accepts_numpy_arrays():
  A = np.eye(3, dtype=np.float64)
  b = np.ones(3, dtype=np.float64)

  result = numerical.lu_solver(A, b)

  assert isinstance(result, np.ndarray)


def test_lu_solver_empty_matrix():
  with pytest.raises(ValueError):
    numerical.lu_solver(
      np.empty((0, 0)),
      []
    )


@pytest.mark.parametrize(
  "shape",
  [
    (2, 3),
    (3, 2),
  ]
)
def test_lu_solver_non_square_matrix(shape):
  with pytest.raises(ValueError):
    numerical.lu_solver(
      np.ones(shape),
      np.ones(shape[0])
    )


def test_lu_solver_mismatched_vector_size():
  with pytest.raises(ValueError):
    numerical.lu_solver(
      np.eye(3),
      np.ones(2)
    )
