import numpy as np

from .core import (
  _as_vector,
  _check_status,
  _interpolation_functions,
  _lib,
  _double_pointer
)



def interpolation(x, y, samples, method="newton"):
  x = _as_vector(x)
  y = _as_vector(y)

  n = x.size

  if n != y.size:
    raise ValueError("x and y must have same size") from None

  if n == 0:
    raise ValueError("x and y must not be empty")

  if not np.all(np.diff(x) > 0):
    raise ValueError("x must be strictly increasing")

  if isinstance(samples, (bool, np.bool_)) or not isinstance(samples, (int, np.integer)):
    raise TypeError("samples must be an integer")

  if samples < 2:
    raise ValueError("samples must be at least 2")

  if not isinstance(method, str):
    raise TypeError("method must be a string")
  method = method.lower()

  try:
    func = _interpolation_functions[method]
  except KeyError:
    raise ValueError("method must be 'newton' or 'lagrange'") from None

  p = np.empty(samples, dtype=np.float64)

  status = func(
    n,
    x.ctypes.data_as(_double_pointer),
    y.ctypes.data_as(_double_pointer),
    samples,
    p.ctypes.data_as(_double_pointer)
  )

  _check_status(status, "interpolation")

  return p



def chebyshev_nodes(start, end, n):
  if isinstance(start, (bool, np.bool_)) or not isinstance(start, (int, float, np.integer, np.floating)):
    raise TypeError("start must be a real number")
  
  if isinstance(end, (bool, np.bool_)) or not isinstance(end, (int, float, np.integer, np.floating)):
    raise TypeError("end must be a real number")

  if not np.isfinite(start) or not np.isfinite(end):
    raise ValueError("start and end must be finite")
  
  if isinstance(n, (bool, np.bool_)) or not isinstance(n, (int, np.integer)):
    raise TypeError("n must be an integer")

  if end <= start:
    raise ValueError("start must be less than end")
  
  if n <= 0:
    raise ValueError("n must be greater than 0")

  nodes = np.empty(n, dtype=np.float64)

  status = _lib.chebyshev_nodes(
    start,
    end,
    n,
    nodes.ctypes.data_as(_double_pointer)
  )

  _check_status(status, "chebyshev nodes")

  return nodes
