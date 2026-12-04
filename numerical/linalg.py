import numpy as np

from .core import (
  _as_matrix,
  _as_vector,
  _check_status,
  _lib,
  _ls_functions,
  _double_pointer,
  _size_t_pointer
)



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

  _check_status(status, "least squares")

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

  _check_status(status, "svd")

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

  _check_status(status, "qr")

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

  _check_status(status, "lu")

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

  _check_status(status, "lu solver")

  return x
