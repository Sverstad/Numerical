import numpy as np

from .core import (
  _check_status,
  _quadrature_functions,
  _double_pointer,
  _double_func
)



def quadrature(f, n, a, b, method="trapez"):
  """
  Computes the definite integral of a function over an interval
  using the specified numerical integration method.

  Parameters
  ----------
  f : callable
    Function to be integrated.

    The function must accept a single real number and return
    a real number.

  n : int
    Number of subintervals used in the numerical integration.
    Must be greater than zero.

    For Simpson's 1/3 rule, n must also be even.

  a : float
    Beginning of the integration interval. Must be finite.

  b : float
    End of the integration interval. Must be finite.

  method : str, optional
    Numerical integration method to use.
    Available methods are:

    - 'trapez': Composite trapezoidal rule.
    - 'simpsons': Simpson's 1/3 rule.

    The default is 'trapez'. The method name is case-insensitive.

  Returns
  -------
  float
    Calculated value of the definite integral over [a, b].

  Raises
  ------
  TypeError
    If f is not callable.
    If a or b is not a real number.
    If n is not an integer.
    If method is not a string.
    Boolean values are not accepted as real numbers or integers.

  ValueError
    If a or b is non-finite.
    If n is not greater than zero.
    If method is not 'trapez' or 'simpsons'.
    If n is odd when using Simpson's 1/3 rule.

  NumericalError
    If the underlying C routine fails, including if the computed
    integral is non-finite.

  Examples
  --------
  .. code-block:: python

    import numerical

    f = lambda x: x**2

    trapezoidal = numerical.quadrature(
        f, n=100, a=0.0, b=1.0, method="trapez"
    )
    simpsons = numerical.quadrature(
        f, n=100, a=0.0, b=1.0, method="simpsons"
    )

    print(trapezoidal)
    print(simpsons)
  """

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

  if method == "simpsons" and n % 2 != 0:
    raise ValueError("for simpsons n must be even")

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
