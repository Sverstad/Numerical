import numpy as np
import pytest

import numerical



@pytest.mark.parametrize("method", ["bernstein", "de_casteljau"])
def test_bezier_2D_call(method):
  matrix = [
    [0, 0, 1, 2, 2, 2, 3, 0]
  ]

  result = numerical.bezier(matrix, 100, method, 2)

  assert isinstance(result, tuple)
  assert len(result) == 2

  for array in result:
    assert isinstance(array, np.ndarray)
    assert array.shape == (100,)
    assert array.dtype == np.float64



@pytest.mark.parametrize("method", ["bernstein", "de_casteljau"])
def test_bezier_3D_call(method):
  matrix = [
    [0, 0, 0, 1, 2, 3, 2, 2, 3, 3, 0, 0]
  ]

  result = numerical.bezier(matrix, 100, method, 3)

  assert isinstance(result, tuple)
  assert len(result) == 3

  for array in result:
    assert isinstance(array, np.ndarray)
    assert array.shape == (100,)
    assert array.dtype == np.float64



@pytest.mark.parametrize(
  "dimensions",
  [
    True,
    False,
    2.0,
    "2",
    None,
  ]
)
def test_bezier_invalid_dimensions_type(dimensions):
  with pytest.raises(TypeError):
    numerical.bezier(
      [[0, 0, 1, 2, 2, 2, 3, 0]],
      10,
      dimensions=dimensions
    )


@pytest.mark.parametrize("dimensions", [0, 1, 4, -1])
def test_bezier_invalid_dimensions_value(dimensions):
  with pytest.raises(ValueError):
    numerical.bezier(
      [[0, 0, 1, 2, 2, 2, 3, 0]],
      10,
      dimensions=dimensions
    )


def test_bezier_accepts_numpy_dimensions():
  result = numerical.bezier(
    [[0, 0, 1, 2, 2, 2, 3, 0]],
    10,
    dimensions=np.int64(2)
  )

  assert isinstance(result, tuple)
  assert len(result) == 2



def test_bezier_empty_matrix():
  with pytest.raises(ValueError):
    numerical.bezier([], 10)


def test_bezier_invalid_2D_matrix_shape():
  with pytest.raises(ValueError):
    numerical.bezier(
      [[0, 0, 1, 2, 2, 2]],
      10,
      dimensions=2
    )


def test_bezier_invalid_3D_matrix_shape():
  with pytest.raises(ValueError):
    numerical.bezier(
      [[0, 0, 0, 1, 2, 3, 2, 2]],
      10,
      dimensions=3
    )


def test_bezier_2D_rejects_3D_matrix():
  with pytest.raises(ValueError):
    numerical.bezier(
      [[0, 0, 0, 1, 2, 3, 2, 2, 3, 3, 0, 0]],
      10,
      dimensions=2
    )


def test_bezier_3D_rejects_2D_matrix():
  with pytest.raises(ValueError):
    numerical.bezier(
      [[0, 0, 1, 2, 2, 2, 3, 0]],
      10,
      dimensions=3
    )



@pytest.mark.parametrize(
  "samples",
  [
    True,
    False,
    10.0,
    "10",
    None,
  ]
)
def test_bezier_invalid_samples_type(samples):
  with pytest.raises(TypeError):
    numerical.bezier(
      [[0, 0, 1, 2, 2, 2, 3, 0]],
      samples
    )


@pytest.mark.parametrize("samples", [0, 1, -1])
def test_bezier_invalid_samples_value(samples):
  with pytest.raises(ValueError):
    numerical.bezier(
      [[0, 0, 1, 2, 2, 2, 3, 0]],
      samples
    )


def test_bezier_accepts_numpy_samples():
  result = numerical.bezier(
    [[0, 0, 1, 2, 2, 2, 3, 0]],
    np.int64(10)
  )

  assert isinstance(result, tuple)
  assert len(result) == 2



def test_bezier_method_is_case_insensitive():
  result = numerical.bezier(
    [[0, 0, 1, 2, 2, 2, 3, 0]],
    10,
    "BERNSTEIN"
  )

  assert isinstance(result, tuple)


def test_bezier_invalid_method_type():
  with pytest.raises(TypeError):
    numerical.bezier(
      [[0, 0, 1, 2, 2, 2, 3, 0]],
      10,
      123
    )


def test_bezier_invalid_method():
  with pytest.raises(ValueError):
    numerical.bezier(
      [[0, 0, 1, 2, 2, 2, 3, 0]],
      10,
      "invalid"
    )



@pytest.mark.parametrize(
  "method,dimensions",
  [
    ("bernstein", 2),
    ("bernstein", 3),
    ("de_casteljau", 2),
    ("de_casteljau", 3),
  ]
)
def test_bezier_function_dispatch(method, dimensions):
  from numerical.core import _bezier_functions

  expected = method + str(dimensions) + "D"

  assert expected in _bezier_functions
