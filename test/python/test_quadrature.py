import numpy as np
import pytest

import numerical


@pytest.mark.parametrize("method", ["trapez", "simpsons"])
def test_quadrature_call(method):
  def f(x):
    return x**2

  result = numerical.quadrature(
    f,
    100,
    0.0,
    1.0,
    method
  )

  assert isinstance(result, float)


def test_quadrature_accepts_numpy_values():
  def f(x):
    return x**2

  result = numerical.quadrature(
    f,
    np.int64(100),
    np.float64(0.0),
    np.float64(1.0)
  )

  assert isinstance(result, float)


def test_quadrature_method_is_case_insensitive():
  def f(x):
    return x**2

  result1 = numerical.quadrature(f, 100, 0.0, 1.0, "trapez")
  result2 = numerical.quadrature(f, 100, 0.0, 1.0, "TRAPEZ")

  assert result1 == result2


def test_quadrature_method_selection():
  def f(x):
    return x**2

  trapez = numerical.quadrature(f, 100, 0.0, 1.0, "trapez")
  simpsons = numerical.quadrature(f, 100, 0.0, 1.0, "simpsons")

  assert isinstance(trapez, float)
  assert isinstance(simpsons, float)


def test_quadrature_invalid_function():
  with pytest.raises(TypeError):
    numerical.quadrature(
      42,
      100,
      0.0,
      1.0
    )


@pytest.mark.parametrize("value", ["100", None, True])
def test_quadrature_invalid_n_type(value):
  with pytest.raises(TypeError):
    numerical.quadrature(
      lambda x: x,
      value,
      0.0,
      1.0
    )


@pytest.mark.parametrize("value", [0, -1])
def test_quadrature_invalid_n_value(value):
  with pytest.raises(ValueError):
    numerical.quadrature(
      lambda x: x,
      value,
      0.0,
      1.0
    )


@pytest.mark.parametrize("value", ["0.0", None, True])
def test_quadrature_invalid_a_type(value):
  with pytest.raises(TypeError):
    numerical.quadrature(
      lambda x: x,
      100,
      value,
      1.0
    )


@pytest.mark.parametrize("value", ["1.0", None, True])
def test_quadrature_invalid_b_type(value):
  with pytest.raises(TypeError):
    numerical.quadrature(
      lambda x: x,
      100,
      0.0,
      value
    )


@pytest.mark.parametrize("value", [np.nan, np.inf, -np.inf])
def test_quadrature_invalid_a_value(value):
  with pytest.raises(ValueError):
    numerical.quadrature(
      lambda x: x,
      100,
      value,
      1.0
    )


@pytest.mark.parametrize("value", [np.nan, np.inf, -np.inf])
def test_quadrature_invalid_b_value(value):
  with pytest.raises(ValueError):
    numerical.quadrature(
      lambda x: x,
      100,
      0.0,
      value
    )


@pytest.mark.parametrize("value", [None, 42])
def test_quadrature_invalid_method_type(value):
  with pytest.raises(TypeError):
    numerical.quadrature(
      lambda x: x,
      100,
      0.0,
      1.0,
      value
    )


def test_quadrature_invalid_method():
  with pytest.raises(ValueError):
    numerical.quadrature(
      lambda x: x,
      100,
      0.0,
      1.0,
      "invalid"
    )
