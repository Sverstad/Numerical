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
  """
  Computes the least squares solution for the system Ax = b
  using the specified method.

  Parameters
  ----------
  A : array_like
    Coefficient matrix with dimensions n by m.
    Must satisfy n >= m > 0 and contain only finite values.
  b : array_like
    Vector of length n containing the right-hand side values.
    Must contain only finite values.
  method : str, optional
    Method used to calculate the least squares solution.
    Available methods are:

    - 'lu': LU decomposition using normal equations.
    - 'qr': QR decomposition.
    - 'svd': Singular value decomposition.

    The default is 'qr'. The method name is case-insensitive.

  Returns
  -------
  numpy.ndarray
    Array of length m containing the least squares solution.

  Raises
  ------
  ValueError
    If A or b contains non-finite values.
    If A does not satisfy n >= m > 0.
    If b does not have the same number of elements as A has rows.
    If method is not 'lu', 'qr', or 'svd'.

  TypeError
    If method is not a string.

  NumericalError
    If the underlying C routine fails.

  Notes
  -----
  The input matrix A and vector b are converted to contiguous
  numpy.float64 arrays before validation.

  Examples
  --------
  .. code-block:: python

    import numpy as np
    import numerical

    A = np.array([
        [1.0, 0.0],
        [1.0, 1.0],
        [1.0, 2.0]
    ])
    b = np.array([1.0, 3.0, 5.0])

    x = numerical.least_squares(A, b, method="qr")
    print(x)
  """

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
  """
  Computes the singular value decomposition of a matrix A.

  Parameters
  ----------
  A : array_like
    Matrix with dimensions n by m.
    Must contain only finite values and satisfy n, m > 0.
  max_sweeps : int, optional
    Maximum number of sweeps. Must be between 1 and 2**32 - 1.
    The default is 100.

  Returns
  -------
  tuple of numpy.ndarray
    A tuple (U, sigma, V) containing:

    U : numpy.ndarray
      Matrix with dimensions n by r.
    sigma : numpy.ndarray
      Array of length r containing the singular values.
    V : numpy.ndarray
      Matrix with dimensions m by r.

    Where r = min(n, m).

  Raises
  ------
  ValueError
    If A contains non-finite values.
    If A does not satisfy n, m > 0.
    If max_sweeps is outside the range [1, 2**32 - 1].

  TypeError
    If max_sweeps is not an integer.
    Boolean values are not accepted as integers.

  NumericalError
    If the underlying C routine fails.

  Notes
  -----
  The input matrix A is converted to a contiguous numpy.float64
  array before validation.

  Examples
  --------
  .. code-block:: python

    import numpy as np
    import numerical

    A = np.array([
        [1.0, 2.0],
        [3.0, 4.0],
        [5.0, 6.0]
    ])

    U, sigma, V = numerical.svd(A)
    A_reconstructed = U @ np.diag(sigma) @ V.T

    print(sigma)
    print(A_reconstructed)
  """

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
  """
  Function: qr
  ------------
  Computes the QR decomposition of a matrix A.

  Parameters
  ----------
  A : array_like
    Matrix with dimensions n by m.
    Must contain only finite values and satisfy n >= m > 0.

  Returns
  -------
  tuple of numpy.ndarray
    A tuple (Q, R) containing:

    Q : numpy.ndarray
      Matrix with dimensions n by m.
    R : numpy.ndarray
      Matrix with dimensions m by m.

  Raises
  ------
  ValueError
    If A contains non-finite values or does not satisfy
    n >= m > 0.

  NumericalError
    If the underlying C routine fails.

  Notes
  -----
  The input matrix A is converted to a contiguous numpy.float64
  array before validation.

  Examples
  --------
  .. code-block:: python

    import numpy as np
    import numerical

    A = np.array([
        [1.0, 2.0],
        [3.0, 4.0],
        [5.0, 6.0]
    ])

    Q, R = numerical.qr(A)
    print(Q)
    print(R)
    print(Q @ R)  # Reconstruct A
  """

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
  """
  Function: lu
  ------------
  Computes the LU decomposition of a square matrix A.

  Parameters
  ----------
  A : array_like
    Square matrix with dimensions n by n.
    Must contain only finite values.

  Returns
  -------
  tuple of numpy.ndarray
    A tuple (L, U, perm) containing:

    L : numpy.ndarray
      Lower triangular matrix with dimensions n by n.
    U : numpy.ndarray
      Upper triangular matrix with dimensions n by n.
    perm : numpy.ndarray
      Permutation vector of length n, with dtype numpy.uintp.

  Raises
  ------
  ValueError
    If A contains non-finite values or is not a non-empty square
    matrix.

  NumericalError
    If the underlying C routine fails.

  Notes
  -----
  The input matrix A is converted to a contiguous numpy.float64
  array before validation.

  Examples
  --------
  .. code-block:: python

    import numpy as np
    import numerical

    A = np.array([
        [3.0, 1.0],
        [1.0, 2.0]
    ])

    L, U, perm = numerical.lu(A)
    print(L)
    print(U)
    print(perm)
  """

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
  """
  Function: lu_solver
  -------------------
  Solves the linear system Ax = b using LU decomposition.

  Parameters
  ----------
  A : array_like
    Square coefficient matrix with dimensions n by n.
    Must contain only finite values.
  b : array_like
    Vector of length n containing the right-hand side values.
    Must contain only finite values.

  Returns
  -------
  numpy.ndarray
    Array of length n containing the solution x.

  Raises
  ------
  ValueError
    If A or b contains non-finite values.
    If A is not a non-empty square matrix.
    If b does not have the same number of elements as A has rows.

  NumericalError
    If the underlying C routine fails, including if A is singular
    or a numerical failure occurs.

  Notes
  -----
  The input matrix A and vector b are converted to contiguous
  numpy.float64 arrays before validation.

  Examples
  --------
  .. code-block:: python

    import numpy as np
    import numerical

    A = np.array([
        [3.0, 1.0],
        [1.0, 2.0]
    ])
    b = np.array([9.0, 8.0])

    x = numerical.lu_solver(A, b)
    print(x)
  """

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
