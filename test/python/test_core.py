import ctypes as ct

import numpy as np
import pytest

import numerical

from numerical.core import (
  _as_matrix,
  _as_vector,
  _check_status,
  _bezier_functions,
  _interpolation_functions,
  _quadrature_functions,
  _ode_functions,
  _ls_functions,
  _double_func,
  _ode_func,
  _lib,
)



def test_numerical_error_is_exception():
  assert issubclass(numerical.NumericalError, RuntimeError)



def test_as_matrix_list():
  result = _as_matrix([[1, 2], [3, 4]])

  assert isinstance(result, np.ndarray)
  assert result.shape == (2, 2)
  assert result.dtype == np.float64


def test_as_matrix_numpy_array():
  A = np.array([[1, 2], [3, 4]], dtype=np.float64)

  result = _as_matrix(A)

  assert isinstance(result, np.ndarray)
  assert result.dtype == np.float64


def test_as_matrix_converts_dtype():
  A = np.array([[1, 2], [3, 4]], dtype=np.int32)

  result = _as_matrix(A)

  assert result.dtype == np.float64


def test_as_matrix_contiguous():
  A = np.arange(24.0).reshape(4, 6)[:, ::2]

  result = _as_matrix(A)

  assert result.flags.c_contiguous


@pytest.mark.parametrize(
  "A",
  [
    [1, 2, 3],
    1.0,
    np.array(1.0),
    np.ones((2, 2, 2)),
  ],
)
def test_as_matrix_invalid_dimensions(A):
  with pytest.raises(ValueError):
    _as_matrix(A)


@pytest.mark.parametrize(
  "A",
  [
    [[np.nan]],
    [[np.inf]],
    [[-np.inf]],
  ],
)
def test_as_matrix_non_finite(A):
  with pytest.raises(ValueError):
    _as_matrix(A)



def test_as_vector_list():
  result = _as_vector([1, 2, 3])

  assert isinstance(result, np.ndarray)
  assert result.shape == (3,)
  assert result.dtype == np.float64


def test_as_vector_numpy_array():
  b = np.array([1, 2, 3], dtype=np.float64)

  result = _as_vector(b)

  assert isinstance(result, np.ndarray)
  assert result.dtype == np.float64


def test_as_vector_converts_dtype():
  b = np.array([1, 2, 3], dtype=np.int32)

  result = _as_vector(b)

  assert result.dtype == np.float64


def test_as_vector_contiguous():
  b = np.arange(10.0)[::2]

  result = _as_vector(b)

  assert result.flags.c_contiguous


@pytest.mark.parametrize(
  "b",
  [
    [[1, 2], [3, 4]],
    1.0,
    np.array(1.0),
  ],
)
def test_as_vector_invalid_dimensions(b):
  with pytest.raises(ValueError):
    _as_vector(b)


@pytest.mark.parametrize(
  "b",
  [
    [np.nan],
    [np.inf],
    [-np.inf],
  ],
)
def test_as_vector_non_finite(b):
  with pytest.raises(ValueError):
    _as_vector(b)



def test_check_status_success():
  _check_status(0, "test")


@pytest.mark.parametrize("status", [1, 2, 3, 4, 5])
def test_check_status_known_errors(status):
  with pytest.raises(numerical.NumericalError):
    _check_status(status, "test")


def test_check_status_unknown_error():
  with pytest.raises(numerical.NumericalError):
    _check_status(999, "test")


@pytest.mark.parametrize(
  "status,description",
  [
    (1, "invalid argument"),
    (2, "non-finite argument"),
    (3, "allocation failed"),
    (4, "numerical failure"),
    (5, "internal error"),
    (999, "unknown status"),
  ],
)
def test_check_status_error_message(status, description):
  with pytest.raises(numerical.NumericalError) as exc:
    _check_status(status, "bezier")

  assert str(exc.value) == (
    f"bezier failed: {description} (status={status})"
  )


def test_check_status_does_not_chain_exception():
  with pytest.raises(numerical.NumericalError) as exc:
    _check_status(1, "test")

  assert exc.value.__cause__ is None



def test_bezier_functions_registered():
  assert set(_bezier_functions) == {
    "bernstein2D",
    "bernstein3D",
    "de_casteljau2D",
    "de_casteljau3D",
  }


def test_interpolation_functions_registered():
  assert set(_interpolation_functions) == {
    "lagrange",
    "newton",
  }


def test_quadrature_functions_registered():
  assert set(_quadrature_functions) == {
    "trapez",
    "simpsons",
  }


def test_ode_functions_registered():
  assert set(_ode_functions) == {
    "euler",
    "rk4",
  }


def test_least_squares_functions_registered():
  assert set(_ls_functions) == {
    "lu",
    "qr",
    "svd",
  }



def test_double_function_signature():
  assert _double_func._restype_ is ct.c_double
  assert _double_func._argtypes_ == (ct.c_double,)


def test_ode_function_signature():
  assert _ode_func._restype_ is ct.c_bool
  assert _ode_func._argtypes_ == (
    ct.c_double,
    ct.POINTER(ct.c_double),
    ct.POINTER(ct.c_double),
  )



def test_bezier_function_signatures():
  for name, func in _bezier_functions.items():
    expected_arg_count = 6 if name.endswith("3D") else 5

    assert func.restype is ct.c_int
    assert len(func.argtypes) == expected_arg_count


def test_interpolation_function_signatures():
  for func in _interpolation_functions.values():
    assert func.restype is ct.c_int
    assert len(func.argtypes) == 5


def test_quadrature_function_signatures():
  for func in _quadrature_functions.values():
    assert func.restype is ct.c_int
    assert len(func.argtypes) == 5


def test_ode_function_signatures():
  for func in _ode_functions.values():
    assert func.restype is ct.c_int
    assert len(func.argtypes) == 7


def test_least_squares_function_signatures():
  for func in _ls_functions.values():
    assert func.restype is ct.c_int
    assert len(func.argtypes) == 5



@pytest.mark.parametrize(
  "name,expected_arg_count",
  [
    ("sv_decomposition", 8),
    ("qr_decomposition", 5),
    ("lu_decomposition", 5),
    ("lu_solver", 4),
    ("chebyshev_nodes", 4),
    ("three_point_first", 4),
    ("three_point_second", 4),
    ("richardson", 3),
    ("romberg", 4),
  ],
)
def test_individual_function_signatures(name, expected_arg_count):
  func = getattr(_lib, name)

  assert func.restype is ct.c_int
  assert len(func.argtypes) == expected_arg_count
