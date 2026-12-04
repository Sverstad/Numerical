import ctypes as ct
from pathlib import Path
import numpy as np
import sys



if sys.platform == "win32":
  _LIB_NAME = "numerical.dll"
elif sys.platform == "linux":
  _LIB_NAME = "libnumerical.so"
elif sys.platform == "darwin":
  _LIB_NAME = "libnumerical.dylib"
else:
  raise RuntimeError(f"Unsupported platform: {sys.platform}")

_LIB_PATH = Path(__file__).resolve().parent / "build" / _LIB_NAME
_lib = ct.CDLL(str(_LIB_PATH))

_STATUS_NAMES = {
  0: "success",
  1: "invalid argument",
  2: "non-finite argument",
  3: "allocation failed",
  4: "numerical failure",
  5: "internal error"
}

_size_t = ct.c_size_t
_size_t_pointer = ct.POINTER(ct.c_size_t)
_int = ct.c_int
_unsigned = ct.c_uint
_double = ct.c_double
_double_pointer = ct.POINTER(ct.c_double)

class NumericalError(RuntimeError):
  """Raised when a C numerical routine fails."""



_ls_functions = {
  "lu": _lib.lu_least_squares,
  "qr": _lib.qr_least_squares,
  "svd": _lib.sv_least_squares
}

for func in _ls_functions.values():
  func.argtypes = [
    _size_t,
    _size_t,
    _double_pointer,
    _double_pointer,
    _double_pointer
  ]
  func.restype = _int

_lib.sv_decomposition.argtypes = [
  _size_t,
  _size_t,
  _size_t,
  _double_pointer,
  _double_pointer,
  _double_pointer,
  _double_pointer,
  _unsigned
]
_lib.sv_decomposition.restype = _int

_lib.qr_decomposition.argtypes = [
  _size_t,
  _size_t,
  _double_pointer,
  _double_pointer,
  _double_pointer
]
_lib.qr_decomposition.restype = _int

_lib.lu_decomposition.argtypes = [
  _size_t,
  _double_pointer,
  _double_pointer,
  _double_pointer,
  _size_t_pointer
]
_lib.lu_decomposition.restype = _int

_lib.lu_solver.argtypes = [
  _size_t,
  _double_pointer,
  _double_pointer,
  _double_pointer
]
_lib.lu_solver.restype = _int



_bezier_functions = {
  "bernstein2D": _lib.bernstein,
  "bernstein3D": _lib.space_bernstein,
  "de_casteljau2D": _lib.de_casteljau,
  "de_casteljau3D": _lib.space_de_casteljau
}

for name, func in _bezier_functions.items():
  func.argtypes = [
    _double_pointer,
    _size_t,
    _size_t,
    _double_pointer,
    _double_pointer
  ]
  if name.endswith("3D"):
    func.argtypes.append(_double_pointer)
  func.restype = _int



_interpolation_functions = {
  "lagrange": _lib.lagrange,
  "newton": _lib.newton
}

for func in _interpolation_functions.values():
  func.argtypes = [
    _size_t,
    _double_pointer,
    _double_pointer,
    _size_t,
    _double_pointer
  ]
  func.restype = _int

_lib.chebyshev_nodes.argtypes = [
  _double,
  _double,
  _size_t,
  _double_pointer
]
_lib.chebyshev_nodes.restype = _int



_quadrature_functions = {
  "trapez": _lib.trapez,
  "simpsons": _lib.simpsons
}

for func in _quadrature_functions.values():
  func.argtypes = [
    ct.CFUNCTYPE(_double, _double),
    _size_t,
    _double,
    _double,
    _double_pointer
  ]
  func.restype = _int



_lib.three_point_first.argtypes = [
  ct.CFUNCTYPE(_double, _double),
  _double,
  _double,
  _double_pointer
]
_lib.three_point_first.restype = _int

_lib.three_point_second.argtypes = [
  ct.CFUNCTYPE(_double, _double),
  _double,
  _double,
  _double_pointer
]
_lib.three_point_second.restype = _int



_lib.richardson.argtypes = [
  _double,
  _double,
  _double_pointer
]
_lib.richardson.restype = _int

_lib.romberg.argtypes = [
  _double,
  _double,
  _unsigned,
  _double_pointer
]
_lib.romberg.restype = _int



def _as_matrix(A):
  A = np.ascontiguousarray(A, dtype=np.float64)

  if A.ndim != 2:
    raise ValueError("A must be a 2D matrix")

  if not np.all(np.isfinite(A)):
    raise ValueError("A must contain only finite values")

  return A



def _as_vector(b):
  b = np.ascontiguousarray(b, dtype=np.float64)

  if b.ndim != 1:
    raise ValueError("b must be a 1D vector")

  if not np.all(np.isfinite(b)):
    raise ValueError("b must contain only finite values")

  return b



def least_squares(A, b, method="qr"):
  A = _as_matrix(A)
  b = _as_vector(b)

  n, m = A.shape

  if m == 0 or n < m:
    raise ValueError("A must satisfy n >= m > 0")

  if b.size != n:
    raise ValueError("b must have the same number of rows as A")

  if not isinstance(method, str):
    raise TypeError("method must be a string")
  method = method.lower()

  try:
    func = _ls_functions[method]
  except KeyError:
    raise ValueError("method must be 'lu', 'qr', or 'svd'") from None

  x = np.empty(m, dtype=np.float64)

  status = func(
    n,
    m,
    A.ctypes.data_as(_double_pointer),
    b.ctypes.data_as(_double_pointer),
    x.ctypes.data_as(_double_pointer)
  )

  if status != 0:
    description = _STATUS_NAMES.get(status, "unknown status")
    raise NumericalError(
      f"{method} least squares failed: {description} "
      f"(status={status})"
    ) from None

  return x



def svd(A, max_sweeps=100):
  A = _as_matrix(A)

  n, m = A.shape
  r = min(n, m)

  if r == 0:
    raise ValueError("A must satisfy n,m > 0")

  if isinstance(max_sweeps, (bool, np.bool_)) or not isinstance(max_sweeps, (int, np.integer)):
    raise TypeError("max_sweeps must be an integer")
  
  if not 1 <= max_sweeps <= 2**32 - 1:
    raise ValueError("max_sweeps must be between 1 and 2**32 - 1")

  max_sweeps = int(max_sweeps)

  U = np.empty((n,r), dtype=np.float64)
  sigma = np.empty(r, dtype=np.float64)
  V = np.empty((m,r), dtype=np.float64)

  status = _lib.sv_decomposition(
    n,
    m,
    r,
    A.ctypes.data_as(_double_pointer),
    U.ctypes.data_as(_double_pointer),
    sigma.ctypes.data_as(_double_pointer),
    V.ctypes.data_as(_double_pointer),
    max_sweeps
  )

  if status != 0:
    description = _STATUS_NAMES.get(status, "unknown status")
    raise NumericalError(
      f"svd failed: {description} "
      f"(status={status})"
    ) from None

  return U, sigma, V



def qr(A):
  A = _as_matrix(A)
  
  n, m = A.shape
  if n == 0 or m == 0 or n < m:
    raise ValueError("A must satisfy n >= m > 0")

  Q = np.empty((n,m), dtype=np.float64)
  R = np.empty((m,m), dtype=np.float64)

  status = _lib.qr_decomposition(
    n,
    m,
    A.ctypes.data_as(_double_pointer),
    Q.ctypes.data_as(_double_pointer),
    R.ctypes.data_as(_double_pointer)
  )

  if status != 0:
    description = _STATUS_NAMES.get(status, "unknown status")
    raise NumericalError(
      f"qr failed: {description} "
      f"(status={status})"
    ) from None

  return Q, R



def lu(A):
  A = _as_matrix(A)

  n, m = A.shape
  if n == 0 or n != m:
    raise ValueError("A must be square")

  L = np.empty((n,n), dtype=np.float64)
  U = np.empty((n,n), dtype=np.float64)
  perm = np.empty(n, dtype=np.uintp)

  status = _lib.lu_decomposition(
    n,
    A.ctypes.data_as(_double_pointer),
    L.ctypes.data_as(_double_pointer),
    U.ctypes.data_as(_double_pointer),
    perm.ctypes.data_as(_size_t_pointer)
  )

  if status != 0:
    description = _STATUS_NAMES.get(status, "unknown status")
    raise NumericalError(
      f"lu failed: {description} "
      f"(status={status})"
    ) from None

  return L, U, perm



def lu_solver(A, b):
  A = _as_matrix(A)
  b = _as_vector(b)
    
  n, m = A.shape

  if n != m or n == 0:
    raise ValueError("A must satisfy n = m > 0")

  if b.size != n:
    raise ValueError("b must have the same number of rows as A")

  x = np.empty(n, dtype=np.float64)

  status = _lib.lu_solver(
    n,
    A.ctypes.data_as(_double_pointer),
    b.ctypes.data_as(_double_pointer),
    x.ctypes.data_as(_double_pointer)
  )

  if status != 0:
    description = _STATUS_NAMES.get(status, "unknown status")
    raise NumericalError(
      f"lu solver failed: {description} "
      f"(status={status})"
    ) from None

  return x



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

  if status != 0:
    description = _STATUS_NAMES.get(status, "unknown status")
    raise NumericalError(
      f"bezier failed: {description} "
      f"(status={status})"
    ) from None

  return return_value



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

  if status != 0:
    description = _STATUS_NAMES.get(status, "unknown status")
    raise NumericalError(
      f"interpolation failed: {description} "
      f"(status={status})"
    ) from None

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

  if status != 0:
    description = _STATUS_NAMES.get(status, "unknown status")
    raise NumericalError(
      f"chebyshev nodes failed: {description} "
      f"(status={status})"
    ) from None

  return nodes



def quadrature(f, n, a, b, method="trapez"):
  if not callable(f):
    raise TypeError("f must be callable")

  f = ct.CFUNCTYPE(_double, _double)(f)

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

  if status != 0:
    description = _STATUS_NAMES.get(status, "unknown status")
    raise NumericalError(
      f"quadrature failed: {description} "
      f"(status={status})"
    ) from None

  return float(area[0])



def first_derivative(f, x, h):
  if not callable(f):
    raise TypeError("f must be callable")

  f = ct.CFUNCTYPE(_double, _double)(f)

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

  if status != 0:
    description = _STATUS_NAMES.get(status, "unknown status")
    raise NumericalError(
      f"derivative failed: {description} "
      f"(status={status})"
    ) from None

  return float(derivative[0])



def second_derivative(f, x, h):
  if not callable(f):
    raise TypeError("f must be callable")

  f = ct.CFUNCTYPE(_double, _double)(f)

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

  if status != 0:
    description = _STATUS_NAMES.get(status, "unknown status")
    raise NumericalError(
      f"derivative failed: {description} "
      f"(status={status})"
    ) from None

  return float(derivative[0])



def richardson(d1, d2):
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

  if status != 0:
    description = _STATUS_NAMES.get(status, "unknown status")
    raise NumericalError(
      f"extrapolation failed: {description} "
      f"(status={status})"
    ) from None

  return float(extrapolation[0])



def romberg(d1, d2, k):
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

  if status != 0:
    description = _STATUS_NAMES.get(status, "unknown status")
    raise NumericalError(
      f"extrapolation failed: {description} "
      f"(status={status})"
    ) from None

  return float(extrapolation[0])
