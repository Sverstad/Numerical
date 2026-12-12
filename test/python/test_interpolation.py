
import numpy as np
import pytest

import numerical



@pytest.mark.parametrize("method", ["newton", "lagrange"])
def test_interpolation_call(method):
  result = numerical.interpolation(
    [0.0, 1.0, 2.0],
    [1.0, 2.0, 3.0],
    3,
    method
  )

  assert isinstance(result, np.ndarray)
  assert result.shape == (3,)
  assert result.dtype == np.float64



def test_interpolation_accepts_numpy_arrays():
  x = np.array([0.0, 1.0, 2.0])
  y = np.array([1.0, 2.0, 3.0])

  result = numerical.interpolation(x, y, 3)

  assert isinstance(result, np.ndarray)



def test_interpolation_method_is_case_insensitive():
  result = numerical.interpolation(
    [0.0, 1.0, 2.0],
    [1.0, 2.0, 3.0],
    3,
    "NEWTON"
  )

  assert isinstance(result, np.ndarray)



def test_interpolation_mismatched_sizes():
  with pytest.raises(ValueError):
    numerical.interpolation([0.0, 1.0], [1.0], 3)



def test_interpolation_empty_inputs():
  with pytest.raises(ValueError):
    numerical.interpolation([], [], 3)



@pytest.mark.parametrize(
  "x",
  [
    [[0.0, 1.0], [2.0, 3.0]],
    [0.0, np.nan, 2.0],
    [0.0, np.inf, 2.0],
  ]
)
def test_interpolation_invalid_x_vector(x):
  with pytest.raises(ValueError):
    numerical.interpolation(x, [1.0, 2.0, 3.0], 3)



@pytest.mark.parametrize(
  "y",
  [
    [[1.0, 2.0], [3.0, 4.0]],
    [1.0, np.nan, 3.0],
    [1.0, np.inf, 3.0],
  ]
)
def test_interpolation_invalid_y_vector(y):
  with pytest.raises(ValueError):
    numerical.interpolation([0.0, 1.0, 2.0], y, 3)



@pytest.mark.parametrize(
  "x",
  [
    [0.0, 1.0, 1.0],
    [0.0, 2.0, 1.0],
  ]
)
def test_interpolation_non_increasing_x(x):
  with pytest.raises(ValueError):
    numerical.interpolation(x, [1.0, 2.0, 3.0], 3)



@pytest.mark.parametrize(
  "samples",
  [
    True,
    False,
    3.0,
    "3",
    None,
  ]
)
def test_interpolation_invalid_samples_type(samples):
  with pytest.raises(TypeError):
    numerical.interpolation(
        [0.0, 1.0, 2.0],
        [1.0, 2.0, 3.0],
        samples
    )



@pytest.mark.parametrize("samples", [0, 1, -1])
def test_interpolation_invalid_samples_value(samples):
  with pytest.raises(ValueError):
      numerical.interpolation(
        [0.0, 1.0, 2.0],
        [1.0, 2.0, 3.0],
        samples
      )



def test_interpolation_invalid_method_type():
  with pytest.raises(TypeError):
    numerical.interpolation(
        [0.0, 1.0, 2.0],
        [1.0, 2.0, 3.0],
        3,
        123
    )



def test_interpolation_invalid_method():
  with pytest.raises(ValueError):
    numerical.interpolation(
        [0.0, 1.0, 2.0],
        [1.0, 2.0, 3.0],
        3,
        "invalid"
      )



def test_chebyshev_nodes_call():
  result = numerical.chebyshev_nodes(-1.0, 1.0, 4)

  assert isinstance(result, np.ndarray)
  assert result.shape == (4,)
  assert result.dtype == np.float64



def test_chebyshev_nodes_accepts_numpy_scalars():
  result = numerical.chebyshev_nodes(
    np.float64(-1.0),
    np.float64(1.0),
    np.int64(4)
  )

  assert isinstance(result, np.ndarray)



@pytest.mark.parametrize(
  "start",
  [
    True,
    "0",
    None,
    1 + 2j,
  ]
)
def test_chebyshev_nodes_invalid_start_type(start):
  with pytest.raises(TypeError):
    numerical.chebyshev_nodes(start, 1.0, 4)



@pytest.mark.parametrize(
  "end",
  [
    True,
    "1",
    None,
    1 + 2j,
  ]
)
def test_chebyshev_nodes_invalid_end_type(end):
  with pytest.raises(TypeError):
    numerical.chebyshev_nodes(-1.0, end, 4)



@pytest.mark.parametrize(
  "start,end",
  [
    (np.nan, 1.0),
    (-1.0, np.nan),
    (-np.inf, 1.0),
    (-1.0, np.inf),
  ]
)
def test_chebyshev_nodes_non_finite_bounds(start, end):
  with pytest.raises(ValueError):
    numerical.chebyshev_nodes(start, end, 4)



@pytest.mark.parametrize(
  "n",
  [
    True,
    False,
    4.0,
    "4",
    None,
  ]
)
def test_chebyshev_nodes_invalid_n_type(n):
  with pytest.raises(TypeError):
    numerical.chebyshev_nodes(-1.0, 1.0, n)



@pytest.mark.parametrize(
  "start,end",
  [
    (1.0, 1.0),
    (2.0, 1.0),
  ]
)
def test_chebyshev_nodes_invalid_interval(start, end):
  with pytest.raises(ValueError):
    numerical.chebyshev_nodes(start, end, 4)



@pytest.mark.parametrize("n", [0, -1])
def test_chebyshev_nodes_invalid_n_value(n):
  with pytest.raises(ValueError):
    numerical.chebyshev_nodes(-1.0, 1.0, n)
