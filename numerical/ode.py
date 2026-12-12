import numpy as np

from .core import (
  _as_vector,
  _check_status,
  _ode_functions,
  _double_pointer,
  _ode_func
)



def ode(f, y0, a, b, samples, method="euler"):
  if not callable(f):
    raise TypeError("f must be callable")
  
  def callback(t, y, dydt):
    try:
      y_array = np.ctypeslib.as_array(y, shape=(n,))
      dydt_array = np.ctypeslib.as_array(dydt, shape=(n,))

      dydt_array[:] = f(t, y_array)

      return bool(np.all(np.isfinite(dydt_array)))

    except Exception:
      return False

  callback = _ode_func(callback)

  y0 = _as_vector(y0)

  n = y0.size

  if n == 0:
    raise ValueError("y0 must contain at least one element")

  if isinstance(a, (bool, np.bool_)) or not isinstance(a, (int, float, np.integer, np.floating)):
    raise TypeError("a must be a real number")
  
  if isinstance(b, (bool, np.bool_)) or not isinstance(b, (int, float, np.integer, np.floating)):
    raise TypeError("b must be a real number")

  a = float(a)
  b = float(b)

  if not np.isfinite(a) or not np.isfinite(b):
    raise ValueError("a and b must be finite")
  
  if isinstance(samples, (bool, np.bool_)) or not isinstance(samples, (int, np.integer)):
    raise TypeError("samples must be an integer")
  
  if samples < 2:
    raise ValueError("samples must be at least 2")

  if not isinstance(method, str):
    raise TypeError("method must be a string")
  method = method.lower()

  try:
    func = _ode_functions[method]
  except KeyError:
    raise ValueError("method must be 'euler' or 'rk4'") from None

  result = np.empty((samples,n), dtype=np.float64)

  status = func(
    n,
    callback,
    y0.ctypes.data_as(_double_pointer),
    a,
    b,
    samples,
    result.ctypes.data_as(_double_pointer)
  )

  _check_status(status, "ode")

  return result
