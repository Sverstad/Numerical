# Numerical

Numerical is a numerical computing library implemented in C with a Python interface. It provides numerical algorithms for interpolation, differentiation, integration, linear algebra, ordinary differential equations, extrapolation, and Bézier curves.

The Python interface uses NumPy for array handling and `ctypes` to communicate with the underlying C library.

## Features

- **Bézier curves:** Bernstein and De Casteljau algorithms for 2D and 3D curves.
- **Differentiation:** Three-point numerical approximations of first and second derivatives.
- **Extrapolation:** Richardson extrapolation and Romberg extrapolation.
- **Interpolation:** Newton and Lagrange polynomial interpolation, with Chebyshev nodes.
- **Linear algebra:** LU decomposition, QR decomposition, singular value decomposition (SVD), and least-squares solutions.
- **Ordinary differential equations:** Euler and fourth-order Runge–Kutta (RK4) methods.
- **Numerical integration:** Composite trapezoidal and Simpson's 1/3 rules.

## Requirements

- Python 3.9 or later
- NumPy 1.24 or later
- Python `build` package
- GCC or another compatible C compiler
- GNU Make

## Installation

Clone the repository:

```bash
git clone https://github.com/Sverstad/Numerical
cd Numerical
```

The library can be built and installed using the provided Makefile.

To build the native C library:

```bash
make
```

To build and install the Python package:

```bash
make install
```

By default, the installation uses the system Python interpreter. To specify another interpreter, pass its path through the `python` variable:

```bash
make install python=/path/to/python
```

For example, to install into a virtual environment:

```bash
python -m venv .venv
make install python=.venv/bin/python
```

## Usage

The Python interface is exposed through the `numerical` package.

### Interpolation

The interpolation function supports Newton and Lagrange polynomial interpolation.

```python
import numpy as np
import numerical

x = np.array([0.0, 1.0, 2.0])
y = np.array([0.0, 1.0, 4.0])

result = numerical.interpolation(
    x,
    y,
    samples=5,
    method="newton"
)

print(result)
```

### Ordinary differential equations

The ODE solver supports the Euler and fourth-order Runge–Kutta methods.

The following example solves the equation \(y'=-y\), with the initial condition \(y(0)=1\), over the interval \([0,1]\).

```python
import numpy as np
import numerical

def f(t, y):
    return -y

y0 = np.array([1.0])

solution = numerical.ode(
    f,
    y0,
    0.0,
    1.0,
    samples=100,
    method="rk4"
)

t = np.linspace(0.0, 1.0, 100)
```

### QR decomposition

The QR decomposition factors a matrix into an orthogonal matrix \(Q\) and an upper triangular matrix \(R\).

```python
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

# Reconstruct the original matrix
print(Q @ R)
```

### Numerical integration

The quadrature function supports the composite trapezoidal rule and Simpson's 1/3 rule.

```python
import numerical

def f(x):
    return x**2

result = numerical.quadrature(
    f,
    n=100,
    a=0.0,
    b=1.0,
    method="simpsons"
)

print(result)
```

## Python API

The following functions are exposed through the top-level `numerical` package.

| Function | Description |
|---|---|
| `bezier()` | Computes Bézier curves using the Bernstein or De Casteljau algorithm. |
| `first_derivative()` | Approximates the first derivative using a three-point method. |
| `second_derivative()` | Approximates the second derivative using a three-point method. |
| `richardson()` | Performs Richardson extrapolation. |
| `romberg()` | Performs Romberg extrapolation. |
| `interpolation()` | Performs Newton or Lagrange polynomial interpolation. |
| `chebyshev_nodes()` | Generates Chebyshev nodes over an interval. |
| `lu()` | Computes an LU decomposition. |
| `lu_solver()` | Solves a linear system using LU decomposition. |
| `qr()` | Computes a QR decomposition. |
| `svd()` | Computes a singular value decomposition. |
| `least_squares()` | Computes a least-squares solution using LU, QR, or SVD. |
| `ode()` | Solves an ordinary differential equation using Euler or RK4. |
| `quadrature()` | Performs numerical integration using the trapezoidal or Simpson's 1/3 rule. |

### Function parameters

| Function | Parameters |
|---|---|
| `bezier()` | `matrix`, `samples`, `method`, `dimensions` |
| `first_derivative()` | `f`, `x`, `h` |
| `second_derivative()` | `f`, `x`, `h` |
| `richardson()` | `d1`, `d2` |
| `romberg()` | `d1`, `d2`, `k` |
| `interpolation()` | `x`, `y`, `samples`, `method` |
| `chebyshev_nodes()` | `start`, `end`, `n` |
| `lu()` | `A` |
| `lu_solver()` | `A`, `b` |
| `qr()` | `A` |
| `svd()` | `A`, `max_sweeps` |
| `least_squares()` | `A`, `b`, `method` |
| `ode()` | `f`, `y0`, `a`, `b`, `samples`, `method` |
| `quadrature()` | `f`, `n`, `a`, `b`, `method` |

### Available methods

| Function | Supported methods |
|---|---|
| `bezier()` | `bernstein`, `de_casteljau` |
| `interpolation()` | `newton`, `lagrange` |
| `least_squares()` | `lu`, `qr`, `svd` |
| `ode()` | `euler`, `rk4` |
| `quadrature()` | `trapez`, `simpsons` |

## Architecture

Numerical is implemented in C, with a Python interface built on top of the native library.

The numerical algorithms are implemented in `csrc/`, while their public declarations are provided in `include/`. Internal headers and utilities are located in `internal/`.

The Python package communicates with the C implementation through `ctypes`. The Python interface handles argument validation, type checking, and conversion of NumPy arrays into contiguous memory before passing pointers to the native functions.

Native routines return status codes. The Python interface checks these codes and raises `NumericalError` when a native operation fails. Invalid Python arguments are handled through standard Python exceptions such as `TypeError` and `ValueError`.

The native shared library is loaded from `numerical/lib/`. The library filename depends on the operating system:

- Linux: `libnumerical.so`
- macOS: `libnumerical.dylib`
- Windows: `numerical.dll`

## Project structure

```text
Numerical/
├── csrc/               # C implementations
├── include/            # Public C headers
├── internal/           # Internal headers and utilities
├── numerical/          # Python package
│   └── lib/            # Native shared libraries
├── test/
│   ├── c/              # C tests
│   └── python/         # Python tests
├── Makefile
├── pyproject.toml
├── LICENSE
└── README.md
```

## Testing

The project includes tests for both the C implementation and the Python interface.

Run the complete test suite:

```bash
make test
```

Run only the C tests:

```bash
make test-c
```

Run only the Python tests:

```bash
make test-python
```

## Build cleanup

Generated build files can be removed using:

```bash
make clean
```

## Error handling

The Python interface uses `NumericalError` for errors reported by native numerical routines.

Invalid arguments passed to the Python interface raise standard Python exceptions, including `TypeError` and `ValueError`.

## License

This project is licensed under the MIT License. See [LICENSE](LICENSE) for details.