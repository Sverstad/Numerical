"""
Numerical
---------
Numerical is a numerical computing library implemented in C with a Python interface.
The Python interface uses NumPy for array handling and ctypes to communicate with the underlying C library.

Provides numerical methods for:
- Bezier curves
- Numerical differentiation
- Richardson and Romberg extrapolation
- Polynomial interpolation
- Linear algebra and matrix decompositions
- Ordinary differential equations
- Numerical integration
"""



from .core import (
  NumericalError
)

from .bezier import (
  bezier
)

from .derivatives import (
  first_derivative,
  second_derivative
)

from .extrapolation import (
  richardson,
  romberg
)

from .interpolation import (
  interpolation,
  chebyshev_nodes
)

from .linalg import (
  least_squares,
  svd,
  qr,
  lu,
  lu_solver
)

from .ode import (
  ode
)

from .quadrature import (
  quadrature
)



__all__ = [
  "NumericalError",

  "bezier",

  "first_derivative",
  "second_derivative",

  "richardson",
  "romberg",

  "interpolation",
  "chebyshev_nodes",

  "least_squares",
  "svd",
  "qr",
  "lu",
  "lu_solver",

  "ode",

  "quadrature",
]
