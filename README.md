# Numerical

Numerical is a numerical computing library implemented in C with a Python interface. It provides numerical algorithms for interpolation, differentiation, integration, linear algebra, ordinary differential equations, extrapolation, and Bézier curves.

The Python interface uses NumPy for array handling and `ctypes` to communicate with the underlying C library.

```python
import numerical

f = lambda x: x**2

result = numerical.quadrature(
    f, n=100, a=0.0, b=1.0, method="simpsons"
)

print(result)  # Approximately 0.333333
```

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
- Python `pytest` package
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

By default, the Makefile uses the `python` executable found in your PATH.
To specify another interpreter, override the `PYTHON` Make variable:

```bash
make install PYTHON=/path/to/python
```

For example, to install into a virtual environment:

```bash
python -m venv .venv
make install PYTHON=.venv/bin/python
```

On Windows:

```bash
python -m venv .venv
make install PYTHON=.venv/Scripts/python.exe
```

Make sure `build` is installed in the virtual environment.

## Examples

The examples below use the top-level `numerical` package. NumPy arrays are used for matrix and vector inputs.

### Bézier curves

A 2D Bézier segment is defined by four control points. Each row of `matrix` contains the eight coordinate values for one segment.

```python
import numerical

matrix = [[0.0, 0.0, 1.0, 2.0, 2.0, 2.0, 3.0, 0.0]]
x, y = numerical.bezier(matrix, samples=50, method="bernstein")

print(x)
print(y)
```

For a 3D curve, provide three coordinates per control point and set `dimensions=3`:

```python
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
```

### Numerical differentiation

`first_derivative()` and `second_derivative()` approximate derivatives at a point using a three-point formula. The step size `h` must be positive.

```python
import numerical

f = lambda x: x**3
x = 2.0
h = 1e-4

first = numerical.first_derivative(f, x, h)
second = numerical.second_derivative(f, x, h)

print(first)
print(second)
```

### Extrapolation

Richardson and Romberg extrapolation combine estimates computed at different step sizes. In this example, trapezoidal estimates are computed using `n` and `2*n` subintervals. For the trapezoidal rule, the leading error is proportional to the square of the step size, so `k=1` is used with `romberg()`.

```python
import numerical

f = lambda x: x**2
coarse = numerical.quadrature(f, n=10, a=0.0, b=1.0, method="trapez")
fine = numerical.quadrature(f, n=20, a=0.0, b=1.0, method="trapez")

richardson_result = numerical.richardson(fine, coarse)
romberg_result = numerical.romberg(fine, coarse, k=1)

print(richardson_result)
print(romberg_result)
```

### Polynomial interpolation

`interpolation()` evaluates the interpolating polynomial at uniformly spaced points over the interval covered by `x`. Both Newton and Lagrange methods are supported.

```python
import numerical

x = [0.0, 1.0, 2.0]
y = [0.0, 1.0, 4.0]

values = numerical.interpolation(x, y, samples=5, method="newton")
print(values)
```

`chebyshev_nodes()` generates ascending Chebyshev nodes strictly inside the specified interval. They can be used as interpolation points:

```python
import numerical

x = numerical.chebyshev_nodes(-1.0, 1.0, n=5)
y = x**2

values = numerical.interpolation(x, y, samples=20, method="lagrange")
print(x)
print(values)
```

### Linear algebra

`lu()` returns the lower-triangular matrix `L`, upper-triangular matrix `U`, and permutation vector `perm` from an LU decomposition.

```python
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
```

`lu_solver()` solves a square linear system `Ax = b` using LU decomposition:

```python
import numpy as np
import numerical

A = np.array([
    [3.0, 1.0],
    [1.0, 2.0]
])
b = np.array([9.0, 8.0])

x = numerical.lu_solver(A, b)
print(x)
```

`qr()` computes the QR decomposition of a matrix with at least as many rows as columns:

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
print(Q @ R)  # Reconstruct A
```

`svd()` returns the thin singular value decomposition `(U, sigma, V)`, where `sigma` contains the singular values:

```python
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
```

`least_squares()` computes a least-squares solution for an overdetermined system. The method can be `"lu"`, `"qr"`, or `"svd"`.

```python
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
```

### Ordinary differential equations

The ODE solver supports Euler and fourth-order Runge–Kutta methods. The following example solves `y' = -y` with initial condition `y(0) = 1` over `[0, 1]`. The returned array has one row per sample and one column per solution component.

```python
import numerical

def f(t, y):
    return -y

solution = numerical.ode(
    f,
    y0=[1.0],
    a=0.0,
    b=1.0,
    samples=100,
    method="rk4"
)
print(solution[-1])  # Approximation at t = 1
```

### Numerical integration

`quadrature()` computes a definite integral using either the composite trapezoidal rule (`"trapez"`) or Simpson's 1/3 rule (`"simpsons"`). Simpson's rule requires an even number of subintervals.

```python
import numerical

f = lambda x: x**2

trapezoidal = numerical.quadrature(
    f, n=100, a=0.0, b=1.0, method="trapez"
)
simpsons = numerical.quadrature(
    f, n=100, a=0.0, b=1.0, method="simpsons"
)

print(trapezoidal)
print(simpsons)
```

### Handling native errors

If a native numerical routine reports a failure, the Python interface raises `NumericalError`. Invalid Python arguments raise standard exceptions such as `TypeError` or `ValueError`.

```python
import numerical

try:
    result = numerical.lu_solver(
        [[1.0, 2.0],
        [2.0, 4.0]],
        [3.0, 6.0]
    )
except numerical.NumericalError as error:
    print(f"Numerical operation failed: {error}")
```

## Python API

The following functions are exposed through the top-level `numerical` package.

| Function or class | Description |
|---|---|
| `NumericalError` | Exception raised when a native numerical routine fails. |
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

| Function | Parameters | Return Type |
|---|---|---|
| `bezier()` | `matrix`, `samples`, `method`, `dimensions` | `tuple` of `numpy.ndarray` |
| `first_derivative()` | `f`, `x`, `h` | `float` |
| `second_derivative()` | `f`, `x`, `h` | `float` |
| `richardson()` | `d1`, `d2` | `float` |
| `romberg()` | `d1`, `d2`, `k` | `float` |
| `interpolation()` | `x`, `y`, `samples`, `method` | `numpy.ndarray` |
| `chebyshev_nodes()` | `start`, `end`, `n` | `numpy.ndarray` |
| `lu()` | `A` | `tuple` of `numpy.ndarray` |
| `lu_solver()` | `A`, `b` | `numpy.ndarray` |
| `qr()` | `A` | `tuple` of `numpy.ndarray` |
| `svd()` | `A`, `max_sweeps` | `tuple` of `numpy.ndarray` |
| `least_squares()` | `A`, `b`, `method` | `numpy.ndarray` |
| `ode()` | `f`, `y0`, `a`, `b`, `samples`, `method` | `numpy.ndarray` |
| `quadrature()` | `f`, `n`, `a`, `b`, `method` | `float` |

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
├── csrc/                   # C implementations
├── include/                # Public C headers
├── internal/               # Internal headers and utilities
├── numerical/              # Python package
│   └── lib/                # Native shared libraries
├── test/
│   ├── c/                  # C tests
│   │   └── internal/       # C test framework
│   └── python/             # Python tests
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

Each C test executable has a default timeout of 5 seconds, which can be overridden using `TEST_TIMEOUT_MS`:

```bash
make test-c TEST_TIMEOUT_MS=10000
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