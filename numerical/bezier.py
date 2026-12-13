import numpy as np

from .core import (
  _as_matrix,
  _check_status,
  _double_pointer,
  _bezier_functions
)



def bezier(matrix, samples, method="bernstein", dimensions=2):
  """
  Compute cubic Bezier curves using the specified method.

  Each row of the input matrix defines one cubic Bezier segment.
  Each segment is sampled independently, with samples uniformly
  distributed over the interval [0, 1], including both endpoints.

  Parameters
  ----------
  matrix : array_like
    Control-point matrix containing n rows. Each row must contain
    four control points, with two coordinates per point for 2D
    curves or three coordinates per point for 3D curves.

    For 2D curves, each row has the form:
    [x0, y0, x1, y1, x2, y2, x3, y3].

    For 3D curves, each row has the form:
    [x0, y0, z0, x1, y1, z1, x2, y2, z2, x3, y3, z3].

  samples : int
    Number of samples generated per segment. Must be at least two.

  method : str, optional
    Bezier evaluation method. Available methods are:

    - 'bernstein': Bernstein polynomial representation.
    - 'de_casteljau': De Casteljau's algorithm.

    The default is 'bernstein'. The method name is case-insensitive.

  dimensions : int, optional
    Number of dimensions of the Bezier curves. Must be either 2 or 3.
    The default is 2.

  Returns
  -------
  tuple of numpy.ndarray
    For 2D curves, returns (xp, yp).

    For 3D curves, returns (xp, yp, zp).

    Each returned array has length n * samples and contains the
    corresponding coordinates of the sampled Bezier curves.

    Each segment occupies a contiguous block of samples elements.
    Adjacent segments sharing an endpoint produce duplicate samples
    at their shared boundary.

  Raises
  ------
  TypeError
    If dimensions or samples is not an integer, or if method is not
    a string. Boolean values are not accepted as integers.

  ValueError
    If dimensions is not 2 or 3.
    If the matrix has an invalid shape.
    If samples is less than two.
    If n * samples exceeds 2**32 - 1.
    If method is not 'bernstein' or 'de_casteljau'.

  NumericalError
    If the underlying C routine fails.

  Notes
  -----
  The input matrix is converted using _as_matrix before validation.

  The output arrays contain double-precision floating-point values
  (numpy.float64).

  Examples
  --------
  .. code-block:: python

    import numerical

    matrix = [[0.0, 0.0, 1.0, 2.0, 2.0, 2.0, 3.0, 0.0]]
    x, y = numerical.bezier(matrix, samples=50, method="bernstein")

    print(x)
    print(y)

  .. code-block:: python

    import numerical

    matrix = [[
        0.0, 0.0, 0.0,
        1.0, 2.0, 3.0,
        2.0, 2.0, 3.0,
        3.0, 0.0, 0.0
    ]]

    x, y, z = numerical.bezier(
        matrix,
        samples=50,
        method="de_casteljau",
        dimensions=3
    )
  """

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
