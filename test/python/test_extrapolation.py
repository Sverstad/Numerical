import numpy as np
import pytest

import numerical



def test_richardson_call():
  result = numerical.richardson(1.0, 1.5)

  assert isinstance(result, float)


def test_richardson_accepts_numpy_scalars():
  result = numerical.richardson(
    np.float64(1.0),
    np.float64(1.5)
  )

  assert isinstance(result, float)



def test_romberg_call():
  result = numerical.romberg(1.0, 1.5, 3)

  assert isinstance(result, float)


def test_romberg_accepts_numpy_scalars():
  result = numerical.romberg(
    np.float64(1.0),
    np.float64(1.5),
    np.int64(3)
  )

  assert isinstance(result, float)



@pytest.mark.parametrize(
  "d1",
  [
    True,
    False,
    "1.0",
    None,
    1 + 2j,
  ]
)
def test_richardson_invalid_d1_type(d1):
  with pytest.raises(TypeError):
    numerical.richardson(d1, 1.5)


@pytest.mark.parametrize(
  "d2",
  [
    True,
    False,
    "1.5",
    None,
    1 + 2j,
  ]
)
def test_richardson_invalid_d2_type(d2):
  with pytest.raises(TypeError):
    numerical.richardson(1.0, d2)


@pytest.mark.parametrize(
  "d1,d2",
  [
    (np.nan, 1.0),
    (1.0, np.nan),
    (np.inf, 1.0),
    (1.0, np.inf),
    (-np.inf, 1.0),
    (1.0, -np.inf),
  ]
)
def test_richardson_non_finite_arguments(d1, d2):
  with pytest.raises(ValueError):
    numerical.richardson(d1, d2)



@pytest.mark.parametrize(
  "d1",
  [
    True,
    False,
    "1.0",
    None,
    1 + 2j,
  ]
)
def test_romberg_invalid_d1_type(d1):
  with pytest.raises(TypeError):
    numerical.romberg(d1, 1.5, 3)


@pytest.mark.parametrize(
  "d2",
  [
    True,
    False,
    "1.5",
    None,
    1 + 2j,
  ]
)
def test_romberg_invalid_d2_type(d2):
  with pytest.raises(TypeError):
    numerical.romberg(1.0, d2, 3)


@pytest.mark.parametrize(
  "d1,d2",
  [
    (np.nan, 1.0),
    (1.0, np.nan),
    (np.inf, 1.0),
    (1.0, np.inf),
    (-np.inf, 1.0),
    (1.0, -np.inf),
  ]
)
def test_romberg_non_finite_arguments(d1, d2):
  with pytest.raises(ValueError):
    numerical.romberg(d1, d2, 3)



@pytest.mark.parametrize(
  "k",
  [
    True,
    False,
    3.0,
    "3",
    None,
  ]
)
def test_romberg_invalid_k_type(k):
  with pytest.raises(TypeError):
    numerical.romberg(1.0, 1.5, k)


@pytest.mark.parametrize("k", [0, -1])
def test_romberg_invalid_k_value(k):
  with pytest.raises(ValueError):
    numerical.romberg(1.0, 1.5, k)


def test_romberg_accepts_maximum_k():
  # Validation only; avoid running an unnecessarily expensive
  # numerical calculation at this extreme value.
  from unittest.mock import patch

  with patch("numerical.extrapolation._lib.romberg", return_value=0):
    result = numerical.romberg(1.0, 1.5, 2**32 - 1)

  assert isinstance(result, float)



@pytest.mark.parametrize(
  "function,args",
  [
    (numerical.richardson, (1.0, 1.5)),
    (numerical.romberg, (1.0, 1.5, 3)),
  ]
)
def test_extrapolation_returns_python_float(function, args):
  result = function(*args)

  assert type(result) is float
