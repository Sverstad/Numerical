import numpy as np

from .core import (
  _as_vector,
  _check_status,
  _interpolation_functions,
  _lib,
  _double_pointer
)



def interpolation(x, y, samples, method="newton"):
  """
  Computes an interpolating polynomial of the provided points using
  the specified interpolation method.

  Parameters
  ----------
  x : array_like
    X coordinates of the points to be interpolated. Must contain
    finite values in strictly increasing order.
  y : array_like
    Y coordinates of the points to be interpolated. Must contain
    finite values. Must have the same size as x.
  samples : int
    Number of samples generated over the interval [x[0], x[n-1]].
    Must be at least two.
  method : str, optional
    Interpolation method. Available methods are:

    - 'newton': Newton's divided differences.
    - 'lagrange': Lagrange form.

    The default is 'newton'. The method name is case-insensitive.

  Returns
  -------
  numpy.ndarray
    Array of length samples containing the interpolated Y coordinates.
    The output samples are uniformly distributed over
    [x[0], x[n-1]].

  Raises
  ------
  TypeError
    If samples is not an integer, or if method is not a string.
    Boolean values are not accepted as integers.

  ValueError
    If x or y contains non-finite values.
    If x and y have different sizes.
    If x and y are empty.
    If x is not strictly increasing.
    If samples is less than two.
    If method is not 'newton' or 'lagrange'.

  NumericalError
    If the underlying C routine fails, including if a computed
    interpolation value is non-finite.

  Notes
  -----
  The input arrays x and y are converted to contiguous
  numpy.float64 arrays before validation.

  Examples
  --------
  .. code-block:: python

    import numerical

    x = [0.0, 1.0, 2.0]
    y = [0.0, 1.0, 4.0]

    values = numerical.interpolation(x, y, samples=5, method="newton")
    print(values)
  """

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
  """
  Computes n Chebyshev nodes on the interval [start, end].

  Parameters
  ----------
  start : float
    Beginning of the interval. Must be finite.
  end : float
    End of the interval. Must be finite and greater than start.
  n : int
    Number of Chebyshev nodes to be calculated. Must be greater
    than zero.

  Returns
  -------
  numpy.ndarray
    Array of length n containing the calculated Chebyshev nodes.

    The generated nodes are ordered in ascending order and are
    located strictly inside the interval (start, end), not at
    its endpoints.

  Raises
  ------
  TypeError
    If start or end is not a real number, or if n is not an integer.
    Boolean values are not accepted as real numbers or integers.

  ValueError
    If start or end is non-finite.
    If start is not strictly less than end.
    If n is not greater than zero.

  NumericalError
    If the underlying C routine fails.

  Examples
  --------
  .. code-block:: python

    import numerical

    x = numerical.chebyshev_nodes(-1.0, 1.0, n=5)
    y = x**2

    values = numerical.interpolation(x, y, samples=20, method="lagrange")
    print(x)
    print(values)
  """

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
