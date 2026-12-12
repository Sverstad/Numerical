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

_LIB_PATH = Path(__file__).resolve().parent / "lib" / _LIB_NAME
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
_double_func = ct.CFUNCTYPE(_double, _double)
_ode_func = ct.CFUNCTYPE(
  ct.c_bool,
  _double,
  _double_pointer,
  _double_pointer
)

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
  b = np.asarray(b, dtype=np.float64)

  if b.ndim != 1:
    raise ValueError("b must be a 1D vector")

  if not np.all(np.isfinite(b)):
    raise ValueError("b must contain only finite values")

  return np.ascontiguousarray(b)



def _check_status(status, operation):
  if status != 0:
    description = _STATUS_NAMES.get(status, "unknown status")
    raise NumericalError(
      f"{operation} failed: {description} "
      f"(status={status})"
    ) from None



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
    _double_func,
    _size_t,
    _double,
    _double,
    _double_pointer
  ]
  func.restype = _int



_lib.three_point_first.argtypes = [
  _double_func,
  _double,
  _double,
  _double_pointer
]
_lib.three_point_first.restype = _int

_lib.three_point_second.argtypes = [
  _double_func,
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



_ode_functions = {
  "euler": _lib.euler,
  "rk4": _lib.rk4
}

for func in _ode_functions.values():
  func.argtypes = [
    _size_t,
    _ode_func,
    _double_pointer,
    _double,
    _double,
    _size_t,
    _double_pointer
  ]
  func.restype = _int
