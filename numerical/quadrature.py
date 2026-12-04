import numpy as np

from .core import (
  _check_status,
  _quadrature_functions,
  _double_pointer,
  _double_func
)



def quadrature(f, n, a, b, method="trapez"):
  if not callable(f):
    raise TypeError("f must be callable")

  f = _double_func(f)

  if isinstance(a, (bool, np.bool_)) or not isinstance(a, (int, float, np.integer, np.floating)):
    raise TypeError("a must be a real number")
  
  if isinstance(b, (bool, np.bool_)) or not isinstance(b, (int, float, np.integer, np.floating)):
    raise TypeError("b must be a real number")

  a = float(a)
  b = float(b)

  if not np.isfinite(a) or not np.isfinite(b):
    raise ValueError("a and b must be finite")
  
  if isinstance(n, (bool, np.bool_)) or not isinstance(n, (int, np.integer)):
    raise TypeError("n must be an integer")
  
  if n <= 0:
    raise ValueError("n must be greater than 0")

  if not isinstance(method, str):
    raise TypeError("method must be a string")
  method = method.lower()

  try:
    func = _quadrature_functions[method]
  except KeyError:
    raise ValueError("method must be 'trapez' or 'simpsons'") from None

  area = np.empty(1, dtype=np.float64)

  status = func(
    f,
    n,
    a,
    b,
    area.ctypes.data_as(_double_pointer)
  )

  _check_status(status, "quadrature")

  return float(area[0])
