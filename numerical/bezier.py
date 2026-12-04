import numpy as np

from .core import (
  _as_matrix,
  _check_status,
  _double_pointer,
  _bezier_functions
)



def bezier(matrix, samples, method="bernstein", dimensions=2):
  matrix = _as_matrix(matrix)

  if isinstance(dimensions, (bool, np.bool_)) or not isinstance(dimensions, (int, np.integer)):
    raise TypeError("dimensions must be an integer")

  if dimensions not in (2, 3):
    raise ValueError("dimensions must be 2 or 3")

  n, m = matrix.shape
  if n < 1 or (m != 8 and dimensions == 2) or (m != 12 and dimensions == 3):
    raise ValueError(
      "matrix must have n >= 1 and "
      "m = 8 for 2D or m = 12 for 3D"
    )

  if isinstance(samples, (bool, np.bool_)) or not isinstance(samples, (int, np.integer)):
    raise TypeError("samples must be an integer")

  if samples < 2:
    raise ValueError("samples must be >= 2")

  if not n * samples <= 2**32 - 1:
    raise ValueError("n * samples must be not exceed 2**32 - 1")

  if not isinstance(method, str):
    raise TypeError("method must be a string")
  method = method.lower()

  func = method + str(dimensions) + "D"

  try:
    func = _bezier_functions[func]
  except KeyError:
    raise ValueError("method must be 'bernstein' or 'de_casteljau'") from None

  xp = np.empty(n * samples, dtype=np.float64)
  yp = np.empty(n * samples, dtype=np.float64)

  if dimensions == 3:
    zp = np.empty(n * samples, dtype=np.float64)
    status = func(
        matrix.ctypes.data_as(_double_pointer),
        n,
        samples,
        xp.ctypes.data_as(_double_pointer),
        yp.ctypes.data_as(_double_pointer),
        zp.ctypes.data_as(_double_pointer)
      )
    return_value = (xp, yp, zp)

  else:
    status = func(
      matrix.ctypes.data_as(_double_pointer),
      n,
      samples,
      xp.ctypes.data_as(_double_pointer),
      yp.ctypes.data_as(_double_pointer)
    )
    return_value = (xp, yp)

  _check_status(status, "bezier")

  return return_value
