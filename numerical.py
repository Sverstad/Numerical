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

_LIB_PATH = Path(__file__).resolve().parent / _LIB_NAME
_lib = ct.CDLL(str(_LIB_PATH))

_STATUS_NAMES = {
  0: "success",
  1: "invalid argument",
  2: "non-finite argument",
  3: "allocation failed",
  4: "numerical failure",
  5: "internal error"
}

_ls_functions = {
  "lu": _lib.lu_least_squares,
  "qr": _lib.qr_least_squares,
  "svd": _lib.sv_least_squares
}

for func in _ls_functions.values():
  func.argtypes = [
    ct.c_size_t,
    ct.c_size_t,
    ct.POINTER(ct.c_double),
    ct.POINTER(ct.c_double),
    ct.POINTER(ct.c_double)
  ]
  func.restype = ct.c_int

_lib.sv_decomposition.argtypes = [
  ct.c_size_t,
  ct.c_size_t,
  ct.c_size_t,
  ct.POINTER(ct.c_double),
  ct.POINTER(ct.c_double),
  ct.POINTER(ct.c_double),
  ct.POINTER(ct.c_double),
  ct.c_uint
]
_lib.sv_decomposition.restype = ct.c_int

_lib.qr_decomposition.argtypes = [
  ct.c_size_t,
  ct.c_size_t,
  ct.POINTER(ct.c_double),
  ct.POINTER(ct.c_double),
  ct.POINTER(ct.c_double)
]
_lib.qr_decomposition.restype = ct.c_int

_lib.lu_decomposition.argtypes = [
  ct.c_size_t,
  ct.POINTER(ct.c_double),
  ct.POINTER(ct.c_double),
  ct.POINTER(ct.c_double),
  ct.POINTER(ct.c_size_t)
]
_lib.lu_decomposition.restype = ct.c_int

_lib.lu_solver.argtypes = [
  ct.c_size_t,
  ct.POINTER(ct.c_double),
  ct.POINTER(ct.c_double),
  ct.POINTER(ct.c_double)
]
_lib.lu_solver.restype = ct.c_int

class NumericalError(RuntimeError):
  """Raised when a C numerical routine fails."""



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
    A.ctypes.data_as(ct.POINTER(ct.c_double)),
    b.ctypes.data_as(ct.POINTER(ct.c_double)),
    x.ctypes.data_as(ct.POINTER(ct.c_double))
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
    A.ctypes.data_as(ct.POINTER(ct.c_double)),
    U.ctypes.data_as(ct.POINTER(ct.c_double)),
    sigma.ctypes.data_as(ct.POINTER(ct.c_double)),
    V.ctypes.data_as(ct.POINTER(ct.c_double)),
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
    A.ctypes.data_as(ct.POINTER(ct.c_double)),
    Q.ctypes.data_as(ct.POINTER(ct.c_double)),
    R.ctypes.data_as(ct.POINTER(ct.c_double))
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
    A.ctypes.data_as(ct.POINTER(ct.c_double)),
    L.ctypes.data_as(ct.POINTER(ct.c_double)),
    U.ctypes.data_as(ct.POINTER(ct.c_double)),
    perm.ctypes.data_as(ct.POINTER(ct.c_size_t))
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
    A.ctypes.data_as(ct.POINTER(ct.c_double)),
    b.ctypes.data_as(ct.POINTER(ct.c_double)),
    x.ctypes.data_as(ct.POINTER(ct.c_double))
  )

  if status != 0:
    description = _STATUS_NAMES.get(status, "unknown status")
    raise NumericalError(
      f"lu solver failed: {description} "
      f"(status={status})"
    ) from None

  return x
