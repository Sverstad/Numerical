import numpy as np

from .core import (
  _check_status,
  _lib,
  _double_pointer
)



def richardson(d1, d2):
  """
  Computes an improved estimate using Richardson extrapolation.

  Parameters
  ----------
  d1 : float
    Estimate with error of order 2 and step size h/2.
  d2 : float
    Estimate with error of order 2 and step size h.

  Returns
  -------
  float
    Calculated extrapolation.

  Raises
  ------
  TypeError
    If d1 or d2 is not a real number.
    Boolean values are not accepted as real numbers.

  ValueError
    If d1 or d2 is non-finite.

  NumericalError
    If the underlying C routine fails, including if the computed
    extrapolation is non-finite.

  Examples
  --------
  .. code-block:: python

    import numerical

    f = lambda x: x**2
    coarse = numerical.quadrature(f, n=10, a=0.0, b=1.0, method="trapez")
    fine = numerical.quadrature(f, n=20, a=0.0, b=1.0, method="trapez")

    richardson_result = numerical.richardson(fine, coarse)
    romberg_result = numerical.romberg(fine, coarse, k=1)

    print(richardson_result)
    print(romberg_result)
  """

  if isinstance(d1, (bool, np.bool_)) or not isinstance(d1, (int, float, np.integer, np.floating)):
    raise TypeError("d1 must be a real number")

  if isinstance(d2, (bool, np.bool_)) or not isinstance(d2, (int, float, np.integer, np.floating)):
    raise TypeError("d2 must be a real number")

  d1 = float(d1)
  d2 = float(d2)

  if not np.isfinite(d1) or not np.isfinite(d2):
    raise ValueError("d1 and d2 must be finite")

  extrapolation = np.empty(1, dtype=np.float64)

  status = _lib.richardson(
    d1,
    d2,
    extrapolation.ctypes.data_as(_double_pointer)
  )

  _check_status(status, "extrapolation")

  return float(extrapolation[0])



def romberg(d1, d2, k):
  """
  Computes an improved estimate using one step of Romberg's method.

  Parameters
  ----------
  d1 : float
    Estimate computed with step size h/2, with leading error term proportional to h^(2*k).
  d2 : float
    Estimate computed with step size h, with leading error term proportional to h^(2*k).
  k : int
    Positive integer defining the order 2*k of the leading error term.

  Returns
  -------
  float
    Calculated extrapolation.

  Raises
  ------
  TypeError
    If d1 or d2 is not a real number, or if k is not an integer.
    Boolean values are not accepted as real numbers or integers.

  ValueError
    If d1 or d2 is non-finite, or if k is outside the range
    [1, 2**32 - 1].

  NumericalError
    If the underlying C routine fails, including if the computed
    extrapolation is non-finite.

  Examples
  --------
  .. code-block:: python

    import numerical

    f = lambda x: x**2
    coarse = numerical.quadrature(f, n=10, a=0.0, b=1.0, method="trapez")
    fine = numerical.quadrature(f, n=20, a=0.0, b=1.0, method="trapez")

    richardson_result = numerical.richardson(fine, coarse)
    romberg_result = numerical.romberg(fine, coarse, k=1)

    print(richardson_result)
    print(romberg_result)
  """

  if isinstance(d1, (bool, np.bool_)) or not isinstance(d1, (int, float, np.integer, np.floating)):
    raise TypeError("d1 must be a real number")

  if isinstance(d2, (bool, np.bool_)) or not isinstance(d2, (int, float, np.integer, np.floating)):
    raise TypeError("d2 must be a real number")

  d1 = float(d1)
  d2 = float(d2)

  if not np.isfinite(d1) or not np.isfinite(d2):
    raise ValueError("d1 and d2 must be finite")

  if isinstance(k, (bool, np.bool_)) or not isinstance(k, (int, np.integer)):
    raise TypeError("k must be an integer")

  if not 1 <= k <= 2**32 - 1:
    raise ValueError("k must be between 1 and 2**32 - 1")

  extrapolation = np.empty(1, dtype=np.float64)

  status = _lib.romberg(
    d1,
    d2,
    k,
    extrapolation.ctypes.data_as(_double_pointer)
  )

  _check_status(status, "extrapolation")

  return float(extrapolation[0])
