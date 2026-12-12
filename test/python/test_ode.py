
import numpy as np
import pytest

import numerical


@pytest.mark.parametrize("method", ["euler", "rk4"])
def test_ode_call(method):
  def f(t, y):
    return -y

  result = numerical.ode(
    f,
    [1.0],
    0.0,
    1.0,
    10,
    method
  )

  assert isinstance(result, np.ndarray)
  assert result.shape == (10, 1)
  assert result.dtype == np.float64


def test_ode_system_call():
  def f(t, y):
    return np.array([-y[0], -2.0 * y[1]])

  result = numerical.ode(
    f,
    [1.0, 2.0],
    0.0,
    1.0,
    10
  )

  assert isinstance(result, np.ndarray)
  assert result.shape == (10, 2)
  assert result.dtype == np.float64


def test_ode_accepts_numpy_initial_values():
  result = numerical.ode(
    lambda t, y: -y,
    np.array([1.0, 2.0]),
    np.float64(0.0),
    np.float64(1.0),
    np.int64(10)
  )

  assert isinstance(result, np.ndarray)
  assert result.shape == (10, 2)


def test_ode_method_is_case_insensitive():
  result = numerical.ode(
    lambda t, y: -y,
    [1.0],
    0.0,
    1.0,
    10,
    "RK4"
  )

  assert isinstance(result, np.ndarray)


def test_ode_empty_initial_values():
  with pytest.raises(ValueError):
    numerical.ode(
      lambda t, y: -y,
      [],
      0.0,
      1.0,
      10
    )


@pytest.mark.parametrize(
  "f",
  [
    None,
    123,
    "function"
  ]
)
def test_ode_invalid_function(f):
  with pytest.raises(TypeError):
    numerical.ode(f, [1.0], 0.0, 1.0, 10)


@pytest.mark.parametrize(
  "value",
  [
    True,
    False,
    "0",
    None,
    1 + 2j
  ]
)
def test_ode_invalid_interval_type(value):
  with pytest.raises(TypeError):
    numerical.ode(
      lambda t, y: -y,
      [1.0],
      value,
      1.0,
      10
    )


@pytest.mark.parametrize(
  "a,b",
  [
    (np.nan, 1.0),
    (0.0, np.nan),
    (-np.inf, 1.0),
    (0.0, np.inf)
  ]
)
def test_ode_non_finite_interval(a, b):
  with pytest.raises(ValueError):
    numerical.ode(
      lambda t, y: -y,
      [1.0],
      a,
      b,
      10
    )


@pytest.mark.parametrize(
  "samples",
  [
    True,
    False,
    10.0,
    "10",
    None
  ]
)
def test_ode_invalid_samples_type(samples):
  with pytest.raises(TypeError):
    numerical.ode(
      lambda t, y: -y,
      [1.0],
      0.0,
      1.0,
      samples
    )


@pytest.mark.parametrize("samples", [0, 1, -1])
def test_ode_invalid_samples_value(samples):
  with pytest.raises(ValueError):
    numerical.ode(
      lambda t, y: -y,
      [1.0],
      0.0,
      1.0,
      samples
    )


@pytest.mark.parametrize("method", [123, None, True])
def test_ode_invalid_method_type(method):
  with pytest.raises(TypeError):
    numerical.ode(
      lambda t, y: -y,
      [1.0],
      0.0,
      1.0,
      10,
      method
    )


def test_ode_invalid_method():
  with pytest.raises(ValueError):
    numerical.ode(
      lambda t, y: -y,
      [1.0],
      0.0,
      1.0,
      10,
      "invalid"
    )
