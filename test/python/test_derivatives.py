import numpy as np
import pytest

import numerical



def test_first_derivative_call():
  result = numerical.first_derivative(
    lambda x: x**2,
    2.0,
    0.001
  )

  assert isinstance(result, float)


def test_first_derivative_accepts_numpy_scalars():
  result = numerical.first_derivative(
    lambda x: x**2,
    np.float64(2.0),
    np.float64(0.001)
  )

  assert isinstance(result, float)



def test_second_derivative_call():
  result = numerical.second_derivative(
    lambda x: x**2,
    2.0,
    0.001
  )

  assert isinstance(result, float)


def test_second_derivative_accepts_numpy_scalars():
  result = numerical.second_derivative(
    lambda x: x**2,
    np.float64(2.0),
    np.float64(0.001)
  )

  assert isinstance(result, float)



@pytest.mark.parametrize(
  "derivative",
  [
    numerical.first_derivative,
    numerical.second_derivative,
  ]
)
@pytest.mark.parametrize(
  "f",
  [
    123,
    "function",
    None,
    [1, 2, 3],
  ]
)
def test_derivative_invalid_function(derivative, f):
  with pytest.raises(TypeError):
    derivative(f, 2.0, 0.001)



@pytest.mark.parametrize(
  "derivative",
  [
    numerical.first_derivative,
    numerical.second_derivative,
  ]
)
@pytest.mark.parametrize(
  "x",
  [
    True,
    False,
    "2",
    None,
    1 + 2j,
  ]
)
def test_derivative_invalid_x_type(derivative, x):
  with pytest.raises(TypeError):
    derivative(lambda x: x**2, x, 0.001)


@pytest.mark.parametrize(
  "derivative",
  [
    numerical.first_derivative,
    numerical.second_derivative,
  ]
)
@pytest.mark.parametrize(
  "x",
  [
    np.nan,
    np.inf,
    -np.inf,
  ]
)
def test_derivative_non_finite_x(derivative, x):
  with pytest.raises(ValueError):
    derivative(lambda x: x**2, x, 0.001)



@pytest.mark.parametrize(
  "derivative",
  [
    numerical.first_derivative,
    numerical.second_derivative,
  ]
)
@pytest.mark.parametrize(
  "h",
  [
    True,
    False,
    "0.001",
    None,
    1 + 2j,
  ]
)
def test_derivative_invalid_h_type(derivative, h):
  with pytest.raises(TypeError):
    derivative(lambda x: x**2, 2.0, h)


@pytest.mark.parametrize(
  "derivative",
  [
    numerical.first_derivative,
    numerical.second_derivative,
  ]
)
@pytest.mark.parametrize(
  "h",
  [
    np.nan,
    np.inf,
    -np.inf,
  ]
)
def test_derivative_non_finite_h(derivative, h):
  with pytest.raises(ValueError):
    derivative(lambda x: x**2, 2.0, h)


@pytest.mark.parametrize(
  "derivative",
  [
    numerical.first_derivative,
    numerical.second_derivative,
  ]
)
@pytest.mark.parametrize("h", [0, -1, -0.001])
def test_derivative_invalid_h_value(derivative, h):
  with pytest.raises(ValueError):
    derivative(lambda x: x**2, 2.0, h)



@pytest.mark.parametrize(
  "derivative",
  [
    numerical.first_derivative,
    numerical.second_derivative,
  ]
)
def test_derivative_returns_python_float(derivative):
  result = derivative(lambda x: x**2, 2.0, 0.001)

  assert type(result) is float
