import numpy as np

from .core import (
  _as_vector,
  _check_status,
  _ode_functions,
  _double_pointer,
  _ode_func
)



def ode(f, y0, a, b, samples, method="euler"):
  """
  Computes a solution to a system of ordinary differential equations
  using the specified numerical method.

  Parameters
  ----------
  f : callable
    Function defining the differential equation system in the form
    dydt = f(t, y).

    The function receives:
    - t : Current value of the independent variable.
    - y : Current solution vector of length n.

    The function must return a derivative vector of length n.

  y0 : array_like
    Initial values for the solution vector. Must contain at least
    one finite element.

  a : float
    Beginning of the integration interval. Must be finite.

  b : float
    End of the integration interval. Must be finite.

  samples : int
    Number of equally spaced points to calculate on the interval
    [a, b]. Must be at least two.

  method : str, optional
    Numerical method used to solve the differential equation.
    Available methods are:

    - 'euler': Euler's method.
    - 'rk4': Fourth-order Runge-Kutta method.

    The default is 'euler'. The method name is case-insensitive.

  Returns
  -------
  numpy.ndarray
    Array with dimensions (samples, n) containing the calculated
    solution vectors.

    Each row contains the solution vector at an equally spaced
    point on the interval [a, b].

  Raises
  ------
  TypeError
    If f is not callable.
    If a or b is not a real number.
    If samples is not an integer.
    If method is not a string.
    Boolean values are not accepted as real numbers or integers.

  ValueError
    If y0 contains non-finite values.
    If y0 is empty.
    If a or b is non-finite.
    If samples is less than two.
    If method is not 'euler' or 'rk4'.

  NumericalError
    If the underlying C routine fails, including if a computed
    solution value is non-finite.

  Notes
  -----
  The initial vector y0 is converted to a contiguous numpy.float64
  array before validation.

  The callback converts the solution and derivative vectors to
  NumPy arrays. If the supplied function raises an exception or
  produces non-finite derivative values, the callback returns
  False to indicate numerical failure.

  Examples
  --------
  .. code-block:: python

    import numerical

    def f(t, y):
        return -y

    solution = numerical.ode(
        f,
        y0=[1.0],
        a=0.0,
        b=1.0,
        samples=100,
        method="rk4"
    )
    print(solution[-1])  # Approximation at t = 1
  """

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
