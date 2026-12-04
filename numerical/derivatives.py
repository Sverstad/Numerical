import numpy as np

from .core import (
  _check_status,
  _lib,
  _double_pointer,
  _double_func
)



def first_derivative(f, x, h):
  if not callable(f):
    raise TypeError("f must be callable")

  f = _double_func(f)

  if isinstance(x, (bool, np.bool_)) or not isinstance(x, (int, float, np.integer, np.floating)):
    raise TypeError("x must be a real number")

  if isinstance(h, (bool, np.bool_)) or not isinstance(h, (int, float, np.integer, np.floating)):
    raise TypeError("h must be a real number")

  x = float(x)
  h = float(h)

  if not np.isfinite(x) or not np.isfinite(h):
    raise ValueError("x and h must be finite")

  if h <= 0:
    raise ValueError("h must be greater than 0")

  derivative = np.empty(1, dtype=np.float64)

  status = _lib.three_point_first(
    f,
    x,
    h,
    derivative.ctypes.data_as(_double_pointer)
  )

  _check_status(status, "derivative")

  return float(derivative[0])



def second_derivative(f, x, h):
  if not callable(f):
    raise TypeError("f must be callable")

  f = _double_func(f)

  if isinstance(x, (bool, np.bool_)) or not isinstance(x, (int, float, np.integer, np.floating)):
    raise TypeError("x must be a real number")

  if isinstance(h, (bool, np.bool_)) or not isinstance(h, (int, float, np.integer, np.floating)):
    raise TypeError("h must be a real number")

  x = float(x)
  h = float(h)

  if not np.isfinite(x) or not np.isfinite(h):
    raise ValueError("x and h must be finite")

  if h <= 0:
    raise ValueError("h must be greater than 0")

  derivative = np.empty(1, dtype=np.float64)

  status = _lib.three_point_second(
    f,
    x,
    h,
    derivative.ctypes.data_as(_double_pointer)
  )

  _check_status(status, "derivative")

  return float(derivative[0])
