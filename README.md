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

[Installation](#installation) · [Python API](#python-api) · [Numerical accuracy](#numerical-accuracy) · [Error handling](#error-handling) · [Testing](#testing)

- [**Bézier curves**](#bézier-curves) — Bernstein and De Casteljau algorithms for 2D and 3D curves.

- [**Differentiation**](#numerical-differentiation) — Three-point numerical approximations of first and second derivatives.

- [**Extrapolation**](#extrapolation) — Richardson extrapolation and Romberg extrapolation.

- [**Interpolation**](#polynomial-interpolation) — Newton and Lagrange polynomial interpolation, with Chebyshev nodes.

- [**Linear algebra**](#linear-algebra) — LU decomposition, QR decomposition, singular value decomposition (SVD), and least-squares solutions.

- [**Ordinary differential equations**](#ordinary-differential-equations) — Euler and fourth-order Runge–Kutta (RK4) methods.

- [**Numerical integration**](#numerical-integration) — Composite trapezoidal and Simpson's 1/3 rules.

## Requirements

- Python 3.9 or later with pip
- NumPy 1.24 or later (installed automatically)
- GCC or another GCC-compatible C11 compiler with variable-length array support (e.g. Clang)
- GNU Make
- Python `pytest` package (only required for the Python tests)

## Installation

Clone the repository and enter the project directory.

```bash
git clone --depth 1 https://github.com/Sverstad/Numerical
cd Numerical
```

Run `make install` to compile the native library and install the Python package with pip. You can use the virtual environment commands below to choose where to install it.

```bash
make install
```

To compile just the native library, run `make`.

```bash
make
```

The Makefile uses GCC by default. To specify another
compatible compiler, override the `CC` Make variable.

```bash
make install CC=clang
```

If the library has already been compiled using a different
compiler, run `make clean` before rebuilding.

For installation, the Makefile uses `python` from your `PATH` by default. Set `PYTHON` to select a different interpreter.

```bash
make install PYTHON=/path/to/python
```

On Linux or macOS, you can create a virtual environment and install directly into it.

```bash
python -m venv .venv
make install PYTHON=.venv/bin/python
```

On Windows, use the Python executable in `Scripts`.

```bash
python -m venv .venv
make install PYTHON=.venv/Scripts/python.exe
```

Use the same interpreter to run the examples. In a notebook, select a kernel that uses that interpreter. To check that Python finds the installed package, run `import numerical` from outside the repository directory.

## Examples

All examples use the top-level `numerical` package. You can pass lists or NumPy arrays for vector and matrix inputs. The [Python API](#python-api) lists the default arguments and output shapes.

### Bézier curves

`bezier()` evaluates cubic Bézier curves using the Bernstein or De Casteljau algorithm.

Four control points $P_0,P_1,P_2,P_3$ define the cubic Bézier curve

$$\
P(t)=(1-t)^3P_0+3(1-t)^2tP_1\
+3(1-t)t^2P_2+t^3P_3,\
\qquad t\in[0,1].\
$$

#### Bernstein algorithm

With `method="bernstein"`, the implementation uses the power basis representation

$$\
P(t)=a+bt+ct^2+dt^3,\
$$

where

$$\
\begin{aligned}\
a &= P_0, \\\
b &= 3(P_1-P_0), \\\
c &= 3(P_2-P_1)-b, \\\
d &= P_3-P_0-b-c.\
\end{aligned}\
$$

Horner's method evaluates this polynomial as

$$\
P(t)=a+t(b+t(c+td)).\
$$

#### De Casteljau algorithm

With `method="de_casteljau"`, successive linear interpolations give

$$\
\begin{aligned}\
a &= P_0+t(P_1-P_0), \\\
b &= P_1+t(P_2-P_1), \\\
c &= P_2+t(P_3-P_2), \\\
d &= a+t(b-a), \\\
e &= b+t(c-b), \\\
P(t) &= d+t(e-d).\
\end{aligned}\
$$

Both algorithms evaluate each coordinate independently at uniformly spaced parameter values

$$\
t_j=\frac{j}{N-1},\
\qquad j=0,\ldots,N-1,\
$$

where $N\geq 2$ is the number of samples per segment. Both endpoints are included.

#### Control points and output

Each row of `matrix` describes one segment. Enter the four control points in order, with the coordinates of each point together. Use a nonempty matrix with finite entries and shape `(n, 8)` for 2D curves or `(n, 12)` for 3D curves. The default is `dimensions=2`.

`samples` counts points **per segment**. The total `n * samples` must be at most $2^{32}-1$. The result is `(xp, yp)` or `(xp, yp, zp)`, with one flat array of length `n * samples` per coordinate. Each segment occupies a consecutive block. If two segments meet, both blocks include the shared endpoint.

The 2D example returns two arrays of shape `(50,)`.

```python
import numerical

matrix = [[0.0, 0.0, 1.0, 2.0, 2.0, 2.0, 3.0, 0.0]]
x, y = numerical.bezier(matrix, samples=50, method="bernstein")

print(x)
print(y)
```

For a 3D curve, provide three coordinates per control point and set `dimensions=3`.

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

`first_derivative()` and `second_derivative()` approximate derivatives at a point using three-point central difference formulas.

The first derivative is approximated by

$$\
f'(x)\approx\
\frac{f(x+h)-f(x-h)}{2h}.\
$$

The second derivative is approximated by

$$\
f''(x)\approx\
\frac{f(x+h)+f(x-h)-2f(x)}{h^2}.\
$$

Both methods have a truncation error of $O(h^2)$ for sufficiently smooth functions. A non-finite derivative raises `NumericalError`.

Use finite values for `x` and `h`, with `h > 0`. Supply a callable `f` that returns one finite real number at each evaluation point. Both methods evaluate `f` at $x-h$ and $x+h$. `second_derivative()` also evaluates `f` at $x$. Check that these points are in the domain of `f` before calling either method.

Choosing an excessively small step size may increase the error due to floating-point rounding and cancellation.

```python
import numerical

f = lambda x: x**3
x = 2.0
h = 1e-4

first = numerical.first_derivative(f, x, h)
second = numerical.second_derivative(f, x, h)

print(first)   # Approximately 12.0
print(second)  # Approximately 12.0
```

### Extrapolation

Richardson and Romberg extrapolation combine approximations computed at different step sizes to eliminate the leading term in the discretization error.

Let $D(h)$ denote an approximation computed with step size $h$. The arguments `d1` and `d2` correspond to

$$\
d_1=D(h/2), \qquad d_2=D(h).\
$$

`richardson()` assumes a leading error term proportional to $h^2$ and computes

$$\
R=\frac{4d_1-d_2}{3}.\
$$

For a leading error term proportional to $h^{2k}$, `romberg()` computes

$$\
R_k=\frac{4^kd_1-d_2}{4^k-1}.\
$$

Pass the **fine estimate first** and the coarse estimate second. Both must be finite. For `romberg()`, `k` is an integer from 1 through $2^{32}-1$. Choose it from the leading error term of the input estimates. Large values can overflow when the native routine computes $4^k$. With `k=1` the two functions give the same formula. Both raise `NumericalError` for a non-finite result.

If the error admits an expansion in even powers of $h$, the extrapolation improves the error order from $O(h^{2k})$ to $O(h^{2k+2})$.

Each call performs one step. For `k=2`, supply two estimates whose leading errors are proportional to $h^4$. You can obtain these by applying `k=1` to two successive pairs of trapezoidal estimates.

In the following example, trapezoidal estimates are computed using `n` and `2*n` subintervals. Since the composite trapezoidal rule has a leading error term proportional to $h^2$, `k=1` is used with `romberg()`.

```python
import numerical

f = lambda x: x**2
coarse = numerical.quadrature(f, n=10, a=0.0, b=1.0, method="trapez")
fine = numerical.quadrature(f, n=20, a=0.0, b=1.0, method="trapez")

richardson_result = numerical.richardson(fine, coarse)
romberg_result = numerical.romberg(fine, coarse, k=1)

print(richardson_result)  # Approximately 0.333333
print(romberg_result)     # Approximately 0.333333
```

### Polynomial interpolation

`interpolation()` constructs an interpolating polynomial from $n$ distinct nodes $x_0,\ldots,x\_{n-1}$ and their corresponding values $y_0,\ldots,y\_{n-1}$.

The resulting polynomial $P$ has degree at most $n-1$ and satisfies

$$\
P(x_i)=y_i, \qquad i=0,\ldots,n-1.\
$$

#### Lagrange interpolation

The Lagrange interpolating polynomial is given by

$$\
P(t)=\sum\_{i=0}^{n-1}y_iL_i(t),\
$$

where the basis polynomials are

$$\
L_i(t)=\
\prod\_{\substack{j=0 \ j\neq i}}^{n-1}\
\frac{t-x_j}{x_i-x_j}.\
$$

#### Newton interpolation

The Newton interpolating polynomial is given by

$$\
P(t)=\
\sum\_{i=0}^{n-1}c_i\
\prod\_{j=0}^{i-1}(t-x_j),\
$$

where the coefficients are the divided differences

$$\
c_i=f[x_0,\ldots,x_i].\
$$

The divided differences are defined by

$$\
f[x_i]=y_i\
$$

and

$$\
f[x_i,\ldots,x\_{i+k}]=\
\frac{\
f[x\_{i+1},\ldots,x\_{i+k}]\
-f[x_i,\ldots,x\_{i+k-1}]\
}{\
x\_{i+k}-x_i\
}.\
$$

The implementation computes the coefficients in place and evaluates the polynomial using the recurrence

$$\
\begin{aligned}\
p\_{n-1}(t)&=c\_{n-1}, \\\
p_i(t)&=c_i+(t-x_i)p\_{i+1}(t), \\\
P(t)&=p_0(t),\
\end{aligned}\
$$

where $i=n-2,\ldots,0$.

The direct Lagrange implementation requires $O(n^2)$ operations per evaluation point. Newton interpolation requires $O(n^2)$ operations to compute the coefficients, but only $O(n)$ operations per evaluation point, making it more efficient when evaluating the polynomial at many points.

#### Evaluation

Both methods evaluate the interpolating polynomial at the uniformly spaced points

$$\
t_j=x_0+j\frac{x\_{n-1}-x_0}{N-1},\
\qquad j=0,\ldots,N-1,\
$$

where $N\geq 2$ is the number of samples.

Pass `x` and `y` as nonempty, one-dimensional arrays of the same length. Both must contain only finite values. The Python interface requires `x` to be **strictly increasing**. Repeated or decreasing nodes raise `ValueError`.

The result contains only the interpolated values, with shape `(samples,)`. To plot them, use `np.linspace(x[0], x[-1], samples)` for the horizontal coordinates. The example below evaluates the polynomial at `[0, 0.5, 1, 1.5, 2]`.

For a sufficiently smooth function $f$, the interpolation error is given by

$$\
f(t)-P(t)=\
\frac{f^{(n)}(\xi)}{n!}\
\prod\_{i=0}^{n-1}(t-x_i),\
$$

where $\xi$ lies in an interval containing the interpolation nodes and the evaluation point.

```python
import numerical

x = [0.0, 1.0, 2.0]
y = [0.0, 1.0, 4.0]

values = numerical.interpolation(x, y, samples=5, method="newton")
print(values)  # [0.   0.25 1.   2.25 4.  ]
```

#### Chebyshev nodes

`chebyshev_nodes()` maps the roots of the degree $n$ Chebyshev polynomial to $(a,b)$ using

$$\
x_i=\
\frac{a+b}{2}\
+\
\frac{b-a}{2}\
\cos\left(\
\frac{(2(n-i)-1)\pi}{2n}\
\right),\
$$

where $i=0,\ldots,n-1$.

Use finite bounds `start` and `end` with `start < end` and a positive integer `n`. The result has shape `(n,)`. The nodes are in ascending order and lie strictly inside the interval in exact arithmetic.

Chebyshev nodes minimize the maximum magnitude of the nodal product over the specified interval and can reduce oscillations associated with high-degree polynomial interpolation at uniformly spaced nodes (Runge's phenomenon).

In the example below, `chebyshev_nodes()` generates five nodes inside $[-1,1]$. The 20 values returned by `interpolation()` span the first to the last node, approximately $[-0.951057,0.951057]$.

```python
import numerical

x = numerical.chebyshev_nodes(-1.0, 1.0, n=5)
y = x**2

values = numerical.interpolation(x, y, samples=20, method="lagrange")
print(x)
print(values)
```

### Linear algebra

#### LU decomposition

For a square matrix $A\in\mathbb{R}^{n\times n}$, `lu()` uses Gaussian elimination with partial pivoting to compute

$$\
PA=LU,\
$$

where $P$ is a permutation matrix, $L$ is a lower-triangular matrix with unit diagonal, and $U$ is an upper-triangular matrix.

At each elimination step $k$, the pivot row is selected as

$$\
p=\underset{k\leq i\leq n-1}{\mathrm{arg,max}}\left|U\_{ik}\right|.\
$$

After applying the row permutation, the elimination multipliers are computed as

$$\
L\_{ik}=\frac{U\_{ik}}{U\_{kk}},\
\qquad i=k+1,\ldots,n-1.\
$$

The remaining entries are updated according to

$$\
U\_{ij}\leftarrow U\_{ij}-L\_{ik}U\_{kj},\
\qquad i,j=k+1,\ldots,n-1,\
$$

and the entries below the pivot are set to zero.

The function returns `(L, U, perm)`. The zero-based row indices in `perm` have shape `(n,)` and dtype `numpy.uintp`. In NumPy, `A[perm, :]` applies the permutation $P$.

$$\
(PA)*{ij}=A*{\mathrm{perm}[i],j}.\
$$

Use a nonempty square matrix with finite entries. An exactly zero pivot raises `NumericalError`. A very small nonzero pivot can pass this check even for an ill-conditioned system.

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

The next matrix requires a row swap. The check compares `L @ U` with the reordered rows of `A`.

```python
import numpy as np
import numerical

A = np.array([
    [1.0, 2.0],
    [3.0, 4.0]
])

L, U, perm = numerical.lu(A)

print(perm)  # [1 0]
print(np.allclose(A[perm, :], L @ U))  # True
```

#### LU solver

`lu_solver()` solves a square linear system

$$\
Ax=b\
$$

using LU decomposition with partial pivoting.

Given $PA=LU$, the solver first finds $y$ and then $x$ from the triangular systems

$$\
Ly=Pb,\
$$

$$\
Ux=y.\
$$

Forward substitution computes

$$\
y_i=\
\frac{\
(Pb)*i-\displaystyle\sum*{j=0}^{i-1}L\_{ij}y_j\
}{\
L\_{ii}\
},\
$$

for $i=0,\ldots,n-1$.

Backward substitution computes

$$\
x_i=\
\frac{\
y_i-\displaystyle\sum\_{j=i+1}^{n-1}U\_{ij}x_j\
}{\
U\_{ii}\
},\
$$

for $i=n-1,\ldots,0$.

Use a nonempty, nonsingular square matrix `A` with shape `(n, n)` and a one-dimensional right-hand side `b` with shape `(n,)`. All entries must be finite. The returned solution also has shape `(n,)`. Check a computed solution with `np.allclose(A @ x, b)`.

```python
import numpy as np
import numerical

A = np.array([
    [3.0, 1.0],
    [1.0, 2.0]
])
b = np.array([9.0, 8.0])

x = numerical.lu_solver(A, b)
print(x)  # [2. 3.]
```

#### QR decomposition

For $A\in\mathbb{R}^{n\times m}$, `qr()` uses modified Gram–Schmidt orthogonalization to compute the reduced QR decomposition

$$\
A=QR,\
$$

where $Q\in\mathbb{R}^{n\times m}$ has orthonormal columns and $R\in\mathbb{R}^{m\times m}$ is upper triangular.

In exact arithmetic,

$$\
Q^TQ=I_m.\
$$

Let $a_j$ and $q_j$ denote the columns of $A$ and $Q$, respectively. For each column $j=0,\ldots,m-1$, the working vector is initialized as

$$\
v=a_j.\
$$

For each $i=0,\ldots,j-1$, remove the component along $q_i$ using

$$\
\begin{aligned}\
R\_{ij}&=q_i^Tv, \\\
v&\leftarrow v-R\_{ij}q_i.\
\end{aligned}\
$$

Normalize the remaining vector to obtain

$$\
\begin{aligned}\
R\_{jj}&=\lVert v\rVert_2, \\\
q_j&=\frac{v}{R\_{jj}}.\
\end{aligned}\
$$

Modified Gram–Schmidt uses the updated vector for each projection. This generally reduces the loss of orthogonality in floating-point arithmetic compared with classical Gram–Schmidt.

The implementation uses the rank-deficiency tolerance

$$\
\tau=\
\varepsilon\_{\mathrm{mach}}n\
\max\_{0\leq j\leq m-1}\lVert a_j\rVert_2,\
$$

where $\varepsilon\_{\mathrm{mach}}$ is the machine epsilon for double-precision floating-point arithmetic.

A numerical failure is reported if

$$\
R\_{jj}\leq\tau.\
$$

The input matrix must contain only finite values, have at least one column, and satisfy $n\geq m$. The method requires numerically linearly independent columns.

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

Run these checks after the preceding example to verify reconstruction and column orthogonality.

```python
print(np.allclose(Q @ R, A))                   # True
print(np.allclose(Q.T @ Q, np.eye(A.shape[1])))  # True
```

#### Singular value decomposition

For $A\in\mathbb{R}^{n\times m}$, `svd()` uses the one-sided Jacobi method to compute the reduced singular value decomposition

$$\
A=U\Sigma V^T,\
$$

where $r=\min(n,m)$ and

$$\
\begin{aligned}\
U&\in\mathbb{R}^{n\times r}, \\\
\Sigma&\in\mathbb{R}^{r\times r}, \\\
V&\in\mathbb{R}^{m\times r}.\
\end{aligned}\
$$

In exact arithmetic, the orthonormal columns of $U$ and $V$ satisfy

$$\
U^TU=V^TV=I_r.\
$$

The diagonal entries of $\Sigma$ are the singular values, ordered such that

$$\
\sigma_0\geq\sigma_1\geq\cdots\
\geq\sigma\_{r-1}\geq 0.\
$$

The function returns `(U, sigma, V)`. The singular values form a one-dimensional array of shape `(r,)`. The right singular vectors are the columns of `V`, so use `V.T` when reconstructing `A`.

##### One-sided Jacobi method

For $n\geq m$, the working matrices are initialized as

$$\
B=A, \qquad V=I_m.\
$$

For each pair of columns $b_p$ and $b_q$ of $B$, the algorithm computes

$$\
\begin{aligned}\
\alpha&=b_p^Tb_p, \\\
\beta&=b_q^Tb_q, \\\
\gamma&=b_p^Tb_q.\
\end{aligned}\
$$

Pairs for which either computed squared column norm is zero are skipped. A rotation is also skipped if

$$\
\frac{|\gamma|}{\sqrt{\alpha}\sqrt{\beta}}\
\leq\varepsilon\_{\mathrm{mach}},\
$$

where $\varepsilon\_{\mathrm{mach}}$ is the machine epsilon for double-precision floating-point arithmetic.

Otherwise, the Jacobi rotation parameters are computed as

$$\
\begin{aligned}\
\tau&=\frac{\beta-\alpha}{2\gamma}, \\\
t&=\frac{\mathrm{copysign}(1,\tau)}\
{| \tau |+\sqrt{1+\tau^2}}, \\\
c&=\frac{1}{\sqrt{1+t^2}}, \\\
s&=ct.\
\end{aligned}\
$$

The columns are rotated simultaneously according to

$$\
\begin{aligned}\
b_p&\leftarrow cb_p-sb_q, \\\
b_q&\leftarrow sb_p+cb_q.\
\end{aligned}\
$$

The same rotation is applied to the corresponding columns of $V$.

A sweep consists of processing every distinct pair of columns. Sweeps continue until a complete sweep requires no rotations. A numerical failure is reported if convergence is not achieved within `max_sweeps` sweeps.

##### Construction of the singular vectors

After convergence, the norm of each column of $B$ gives a singular value

$$\
\sigma_j=\lVert b_j\rVert_2.\
$$

The singular values and corresponding columns of $B$ and $V$ are sorted in descending order of singular value.

For each nonzero singular value, normalizing the corresponding column gives

$$\
u_j=\frac{b_j}{\sigma_j}.\
$$

For zero singular values, the remaining orthonormal columns are constructed from standard basis vectors using modified Gram–Schmidt orthogonalization.

For wide matrices ($m>n$), the decomposition is computed using $A^T$, and the roles of the left and right singular vectors are exchanged.

Use a nonempty matrix with finite entries. `max_sweeps` defaults to 100 and accepts integers from 1 through $2^{32}-1$. The final sweep that confirms convergence counts toward this limit.

For the matrix below, `sigma` is approximately `[9.52551809, 0.51430058]`. The columns of `U` and `V` can change sign together without changing the reconstruction.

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

Run these checks after the preceding example to verify reconstruction and column orthogonality.

```python
r = len(sigma)

print(np.allclose(U @ np.diag(sigma) @ V.T, A))  # True
print(np.allclose(U.T @ U, np.eye(r)))           # True
print(np.allclose(V.T @ V, np.eye(r)))           # True
```

#### Least squares

`least_squares()` solves the linear least-squares problem

$$\
\min\_{x\in\mathbb{R}^m}\lVert Ax-b\rVert_2^2,\
$$

where $A\in\mathbb{R}^{n\times m}$, $b\in\mathbb{R}^n$, and $n\geq m$.

Supply `A` with shape `(n, m)` and `b` with shape `(n,)`. The returned coefficient vector has shape `(m,)`. All three least-squares methods require finite inputs and `n >= m >= 1`. This restriction includes `method="svd"`. The standalone `svd()` function also accepts wide matrices.

##### LU method

With `method="lu"`, the solver forms the normal equations

$$\
A^TAx=A^Tb.\
$$

The resulting square system is solved using LU decomposition with partial pivoting, followed by forward and backward substitution.

This method requires full column rank. Forming the normal equations squares the condition number because

$$\
\kappa_2(A^TA)=\kappa_2(A)^2.\
$$

Consequently, this method may be less numerically accurate for ill-conditioned matrices.

##### QR method

With `method="qr"`, the reduced QR decomposition

$$\
A=QR\
$$

is used to reduce the least-squares problem to

$$\
Rx=Q^Tb.\
$$

The resulting upper-triangular system is solved using backward substitution.

QR is the default. It requires full numerical column rank and avoids forming $A^TA$, which would square the condition number.

##### SVD method

With `method="svd"`, the singular value decomposition

$$\
A=U\Sigma V^T\
$$

gives the solution through a tolerance-based pseudoinverse

$$\
x=V\Sigma^+U^Tb.\
$$

The singular value tolerance is defined as

$$\
\tau=\varepsilon\_{\mathrm{mach}}n\sigma_0,\
$$

where $\sigma_0$ is the largest singular value.

The diagonal entries of $\Sigma^+$ are computed as

$$\
\sigma_i^+=\
\begin{cases}\
1/\sigma_i, & \sigma_i>\tau, \\\
0, & \sigma_i\leq\tau.\
\end{cases}\
$$

The solver performs the products in the order

$$\
\begin{aligned}\
y&=U^Tb, \\\
z&=\Sigma^+y, \\\
x&=Vz.\
\end{aligned}\
$$

The SVD method can handle rank-deficient matrices.

For rank-deficient systems, the pseudoinverse gives the minimum-norm least-squares solution in exact arithmetic when all nonzero singular values are retained. Discarding small but nonzero singular values instead gives a truncated SVD solution.

The solver uses a fixed limit of 100 sweeps. Only `svd()` exposes the `max_sweeps` argument.

##### Method comparison

| Method | Full column rank required | Time complexity |
| - | - | - |
| LU | Yes | $O(nm^2+m^3)$ |
| QR | Yes | $O(nm^2)$ |
| SVD | No | $O(Snm^2)$ for Jacobi iteration |

Here, $S$ denotes the number of Jacobi sweeps performed.

LU is suitable for well-conditioned, full-rank problems. QR avoids forming the normal equations and is generally a better choice for full-rank least-squares problems. SVD is particularly useful for ill-conditioned or rank-deficient problems, but generally requires more computational work.

##### Fitting a straight line

In the first example, the second column of `A` contains times in seconds and `b` contains positions in metres. The first column of ones lets the fitted line have a nonzero intercept. The fit $s(t)=s_0+vt$ gives `x[0]` as the initial position in metres and `x[1]` as the velocity in metres per second.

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
print(x)  # [1. 2.]
```

##### A rank-deficient system

Here the two columns are identical, so the data determine only the sum of the coefficients.

```python
import numpy as np
import numerical

A = np.array([
    [1.0, 1.0],
    [2.0, 2.0],
    [3.0, 3.0]
])
b = np.array([2.0, 4.0, 6.0])

x = numerical.least_squares(A, b, method="svd")
print(x)  # Approximately [1. 1.]
```

Every solution with $x_0+x_1=2$ fits these data exactly. Of those solutions, $[1,1]^T$ has the smallest Euclidean norm.

### Ordinary differential equations

`ode()` solves initial value problems of the form

$$\
\frac{dy}{dt}=f(t,y), \qquad y(a)=y_0,\
$$

where $y\in\mathbb{R}^n$ and $f:\mathbb{R}\times\mathbb{R}^n\to\mathbb{R}^n$.

The default method is Euler. Select `method="rk4"` for classical fourth-order Runge–Kutta. Both methods use a fixed step size.

Supply `y0` as a nonempty, one-dimensional vector of finite initial values. Use `[1.0]` for a single component. The callable `f(t, y)` receives a scalar time and a NumPy vector. Treat `y` as read-only and return one finite derivative per component, with the same shape as `y0`. NumPy can silently apply a single returned value to every component. If you need to keep a state after the callback returns, save `y.copy()` because the solver reuses its working memory.

For $N$ samples, the step size is

$$\
h=\frac{b-a}{N-1},\
$$

and the solution is evaluated at

$$\
t_i=a+ih, \qquad i=0,\ldots,N-1.\
$$

Use finite bounds `a` and `b` and an integer `samples` of at least 2. Both endpoints are included, so $N$ samples correspond to $N-1$ steps. Setting `b < a` integrates backwards from the initial state at `a`.

The result has shape `(samples, len(y0))`. Row 0 contains the initial state. Column `j` contains the history of component `j`. To plot a component, pair `solution[:, j]` with `np.linspace(a, b, samples)`.

#### Euler's method

With `method="euler"`, the solution is advanced using

$$\
y\_{i+1}=y_i+hf(t_i,y_i).\
$$

Euler's method requires one evaluation of $f$ per integration step. Its local truncation error is $O(h^2)$ and its global error is $O(h)$.

#### Fourth-order Runge–Kutta method

With `method="rk4"`, each step uses the four slopes

$$\
\begin{aligned}\
k_1&=f(t_i,y_i), \\\
k_2&=f\left(t_i+\frac{h}{2},\
y_i+\frac{h}{2}k_1\right), \\\
k_3&=f\left(t_i+\frac{h}{2},\
y_i+\frac{h}{2}k_2\right), \\\
k_4&=f(t_i+h,y_i+hk_3).\
\end{aligned}\
$$

Their weighted average gives the update

$$\
y\_{i+1}=y_i+\
\frac{h}{6}(k_1+2k_2+2k_3+k_4).\
$$

RK4 requires four evaluations of $f$ per integration step. Its local truncation error is $O(h^5)$ and its global error is $O(h^4)$.

#### Method comparison

| Method | Evaluations per step | Local truncation error | Global error |
| - | - | - | - |
| Euler | 1 | $O(h^2)$ | $O(h)$ |
| RK4 | 4 | $O(h^5)$ | $O(h^4)$ |

The local truncation error refers to the one-step error starting from the exact solution. These error orders assume sufficient smoothness and the usual convergence conditions.

Both methods are explicit and use a fixed step size. Neither method provides adaptive step-size control. The step size must be chosen with both accuracy and numerical stability in mind.

#### Example

The following example models exponential decay over $[0,1]$ with the initial value problem

$$\
y'=-y, \qquad y(0)=1,\
$$

whose analytical solution is

$$\
y(t)=e^{-t}.\
$$

Here `solution.shape` is `(100, 1)`. After 99 steps, `solution[-1]` is approximately `[0.36787944]`, in agreement with $e^{-1}$.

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

#### Harmonic oscillator

A harmonic oscillator with unit mass and unit spring constant obeys $x'=v$ and $v'=-x$. The state vector contains position and velocity. Start at rest at $x=1$ and integrate over one period, $2\pi$.

```python
import numpy as np
import numerical

def oscillator(t, y):
    position, velocity = y
    return [velocity, -position]

for method in ("euler", "rk4"):
    states = numerical.ode(
        oscillator, y0=[1.0, 0.0], a=0.0, b=2 * np.pi,
        samples=101, method=method
    )
    position, velocity = states[-1]
    energy = 0.5 * (position**2 + velocity**2)
    print(method, round(energy, 8))
```

The exact energy $E=(x^2+v^2)/2$ stays at 0.5. With 100 steps, Euler gives about 0.74145543 and RK4 gives about 0.49999996. Try `samples=201` to halve the step size and compare the energy errors.

### Numerical integration

`quadrature()` approximates the definite integral

$$\
I=\int_a^b f(x),dx\
$$

using the composite trapezoidal rule (the default) or composite Simpson's 1/3 rule. Supply finite bounds `a` and `b` and a callable `f` that accepts one real number and returns one finite real number at each evaluation point, including the endpoints. Reversing the bounds reverses the sign of the integral. A non-finite result raises `NumericalError`.

The integration interval is divided into $n$ subintervals of equal step size

$$\
h=\frac{b-a}{n},\
$$

with evaluation points

$$\
x_i=a+ih, \qquad i=0,\ldots,n.\
$$

Both methods evaluate the integrand at $n+1$ points. With the same bounds, `n=100` here gives the same grid as `samples=101` in `ode()`.

#### Trapezoidal rule

With `method="trapez"`, the composite trapezoidal rule gives

$$\
T_n=h\left[\
\frac{f(a)+f(b)}{2}\
+\sum\_{i=1}^{n-1}f(x_i)\
\right].\
$$

The method approximates the integrand by a linear polynomial on each subinterval.

For sufficiently smooth functions, the discretization error is $O(h^2)$. The trapezoidal rule is exact for polynomials of degree at most 1 in exact arithmetic.

For $b>a$ and $f\in C^2([a,b])$, the error is given by

$$\
I-T_n=-\frac{b-a}{12}h^2f''(\xi),\
$$

for some $\xi\in(a,b)$.

#### Simpson's rule

With `method="simpsons"`, composite Simpson's rule gives

$$\
S_n=\frac{h}{3}\left[\
f(a)+f(b)\
+4\sum\_{i=1}^{n/2}f(x\_{2i-1})\
+2\sum\_{i=1}^{n/2-1}f(x\_{2i})\
\right].\
$$

The method approximates the integrand by a quadratic polynomial over each pair of consecutive subintervals.

For sufficiently smooth functions, the discretization error is $O(h^4)$. Simpson's rule is exact for polynomials of degree at most 3 in exact arithmetic.

For $b>a$ and $f\in C^4([a,b])$, the error is given by

$$\
I-S_n=-\frac{b-a}{180}h^4f^{(4)}(\xi),\
$$

for some $\xi\in(a,b)$.

Use a positive integer `n`. Simpson's rule requires an even `n` and raises `ValueError` for an odd count.

Applying [Richardson extrapolation](#extrapolation) to two trapezoidal estimates gives the same result as composite Simpson's rule in exact arithmetic. The identity is

$$\
S\_{2n}=\frac{4T\_{2n}-T_n}{3}.\
$$

Both methods use a fixed number of uniformly spaced subintervals and do not provide adaptive quadrature or automatic error estimates.

#### Example

The following example approximates the integral

$$\
\int_0^1 x^2,dx=\frac{1}{3}.\
$$

```python
import numerical

f = lambda x: x**2

trapezoidal = numerical.quadrature(
    f, n=100, a=0.0, b=1.0, method="trapez"
)
simpsons = numerical.quadrature(
    f, n=100, a=0.0, b=1.0, method="simpsons"
)

print(trapezoidal)  # Approximately 0.333350
print(simpsons)     # Approximately 0.333333
```

## Numerical accuracy

The accuracy of numerical approximations depends on the chosen method, step size, properties of the underlying problem, and floating-point arithmetic.

### Convergence orders

The following table summarizes the theoretical error orders of the differentiation, integration, extrapolation, and ordinary differential equation methods.

| Method | Error order |
| - | - |
| Three-point central first derivative | $O(h^2)$ |
| Three-point central second derivative | $O(h^2)$ |
| Composite trapezoidal rule | $O(h^2)$ |
| Composite Simpson's rule | $O(h^4)$ |
| Richardson extrapolation | $O(h^4)$ |
| Romberg extrapolation | $O(h^{2k+2})$ |
| Euler's method | $O(h)$ |
| Fourth-order Runge–Kutta (RK4) | $O(h^4)$ |

The error orders assume sufficiently smooth functions and that the methods operate within their asymptotic convergence regimes.

The error orders for the ODE methods refer to the global error over a fixed integration interval.

Richardson and Romberg extrapolation assume that the step size is halved between successive approximations and that the underlying error admits an asymptotic expansion in even powers of $h$, with leading terms of order $O(h^2)$ and $O(h^{2k})$, respectively.

### Interpretation

When the leading error term is $Ch^p$ with $C$ nonzero, halving the step size reduces the error by approximately a factor of $2^p$ because

$$\
E(h)\approx Ch^p,\
\qquad\
E(h/2)\approx\frac{E(h)}{2^p}.\
$$

This relationship holds when the leading error term dominates and floating-point errors are negligible.

For `quadrature()`, double `n` to halve the step size. For `ode()`, use `2 * samples - 1` to double the number of steps while retaining both endpoints.

### Floating-point arithmetic

The native implementations use double-precision floating-point arithmetic, with machine epsilon approximately

$$\
\varepsilon\_{\mathrm{mach}}\
\approx 2.22\times 10^{-16}.\
$$

Reducing the step size does not necessarily improve accuracy indefinitely. Rounding errors and cancellation may eventually dominate the discretization error, particularly in numerical differentiation.

For polynomial interpolation, accuracy depends on the interpolated function, polynomial degree, and distribution of interpolation nodes.

For linear algebra methods, accuracy depends on the conditioning of the input matrix and the numerical stability of the chosen algorithm.

A successful computation does not guarantee that the returned result is numerically accurate.

## Error handling

| Exception | Typical cause |
| - | - |
| `TypeError` | A non-callable `f`, a non-string `method` or a non-integer sample count |
| `ValueError` | An unsupported method, an invalid shape or range, non-finite input data or repeated interpolation nodes |
| `numerical.NumericalError` | A native routine reports failure, such as a zero LU pivot, a rejected QR column or an SVD sweep limit reached before convergence |

`NumericalError` is a subclass of `RuntimeError`. Its message includes the operation, a description and the native status code.

**Check the domain of your function.** For differentiation and quadrature, `ctypes` can report an exception inside `f` while the call still returns a finite number. Discard the result if a callback fails. For `ode()`, a callback exception or a non-finite derivative raises `NumericalError`.

**Large sample counts.** The native interpolation and ODE routines allocate temporary arrays on the stack. Very large grids can exhaust the stack and terminate the process before Python can raise an exception.

### Handling native errors

The matrix below has proportional rows. LU encounters a zero pivot, so the exception handler prints the failure message.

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

After `import numerical`, call each function with the `numerical.` prefix. Each signature links to its formula and examples. For detailed parameter documentation in Python, try `help(numerical.ode)`.

### Input and output conventions

- **Scalars.** Use finite Python or NumPy integers and floating-point numbers for real arguments. Integer parameters require integer types. Boolean values are invalid for both.

- **Arrays.** Supply finite, real array-like data. The wrappers convert these inputs to contiguous `numpy.float64` arrays. Use a flat vector of shape `(n,)` for a right-hand side or initial state, and a two-dimensional array for a matrix.

- **Results.** A scalar result is a Python `float`. All output arrays are `numpy.ndarray` objects with dtype `numpy.float64` except the LU permutation vector, which uses `numpy.uintp`.

- **Methods.** Method names are case-insensitive strings. The tables list the alternatives to each default.

- **Failures.** See [Error handling](#error-handling) for `numerical.NumericalError` and the behavior of Python callbacks.

### Curves, calculus and interpolation

| Signature | Inputs and methods | Returns |
| - | - | - |
| [`bezier(matrix, samples, method="bernstein", dimensions=2)`](#bézier-curves) | One row per segment. Shape `(n, 8)` for 2D or `(n, 12)` for 3D. `samples >= 2` per segment. Also accepts `"de_casteljau"`. | `(xp, yp)` or `(xp, yp, zp)`, each `(n * samples,)` |
| [`first_derivative(f, x, h)`](#numerical-differentiation) | Scalar function, `h > 0`. Evaluates `f` at `x - h` and `x + h`. | `float` |
| [`second_derivative(f, x, h)`](#numerical-differentiation) | Scalar function, `h > 0`. Uses `x - h`, `x` and `x + h`. | `float` |
| [`richardson(d1, d2)`](#extrapolation) | Fine estimate first, coarse estimate second. Step sizes $h/2$ and $h$. | `float` |
| [`romberg(d1, d2, k)`](#extrapolation) | Fine estimate first. `1 <= k <= 2**32 - 1`. Leading error power $2k$. | `float` |
| [`interpolation(x, y, samples, method="newton")`](#polynomial-interpolation) | Equal-length, nonempty vectors, strictly increasing `x`, `samples >= 2`. Also accepts `"lagrange"`. | Values only, `(samples,)` |
| [`chebyshev_nodes(start, end, n)`](#chebyshev-nodes) | `start < end`, `n >= 1`. | Ascending nodes, `(n,)` |
| [`ode(f, y0, a, b, samples, method="euler")`](#ordinary-differential-equations) | `f(t, y)` returns one derivative per component of `y0`. Use at least two samples, including the endpoints. Also accepts `"rk4"`. | States, `(samples, len(y0))` |
| [`quadrature(f, n, a, b, method="trapez")`](#numerical-integration) | Scalar function, `n >= 1` subintervals. Also accepts `"simpsons"` for even `n`. | `float` |

### Linear algebra functions

Let `A` have shape `(n, m)` with both dimensions positive. Use `r = min(n, m)` for the reduced SVD. For both solvers, `b` has shape `(n,)`.

| Signature | Input requirements and methods | Returns |
| - | - | - |
| [`lu(A)`](#lu-decomposition) | Square. An exactly zero pivot causes failure. | `(L, U, perm)` with shapes `(n, n)`, `(n, n)`, `(n,)` |
| [`lu_solver(A, b)`](#lu-solver) | Square and nonsingular. | Solution, `(n,)` |
| [`qr(A)`](#qr-decomposition) | `n >= m` and numerically independent columns. | `(Q, R)` with shapes `(n, m)`, `(m, m)` |
| [`svd(A, max_sweeps=100)`](#singular-value-decomposition) | Any nonempty matrix. `1 <= max_sweeps <= 2**32 - 1`. | `(U, sigma, V)` with shapes `(n, r)`, `(r,)`, `(m, r)` |
| [`least_squares(A, b, method="qr")`](#least-squares) | `n >= m`. Also accepts `"lu"` and `"svd"`. Choose `"svd"` for rank-deficient matrices. | Coefficients, `(m,)` |

## Architecture

Numerical is implemented in C, with a Python interface built on top of the native library.

The numerical algorithms are implemented in `csrc/`, while their public declarations are provided in `include/`. Internal headers and utilities are located in `internal/`.

The Python package communicates with the C implementation through `ctypes`. The Python interface handles argument validation, type checking, and conversion of NumPy arrays into contiguous memory before passing pointers to the native functions.

Native routines return status codes. The Python interface checks these codes and raises `NumericalError` when a native operation fails. Invalid Python arguments are handled through standard Python exceptions such as `TypeError` and `ValueError`.

The Python package loads the shared library for the current operating system from `numerical/lib/`.

| Operating system | Shared library |
| - | - |
| Linux | `libnumerical.so` |
| macOS | `libnumerical.dylib` |
| Windows | `numerical.dll` |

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

Run tests from the repository root. The C tests require a compiler and Make. The Python tests also need NumPy and `pytest`. The Makefile invokes `pytest` directly from `PATH`, so activate the virtual environment you installed into before running the Python tests.

On Linux or macOS, use `source .venv/bin/activate`. In Windows Command Prompt, use `.venv\Scripts\activate.bat`.

Install `pytest` once with `python -m pip install pytest`. Then run both suites with the following command.

```bash
make test
```

You can also run the C tests independently.

```bash
make test-c
```

Each C test executable has a default timeout of 5 seconds. Set `TEST_TIMEOUT_MS` to change the timeout in milliseconds.

```bash
make test-c TEST_TIMEOUT_MS=10000
```

The Python tests can also run independently.

```bash
make test-python
```

## Build cleanup

This command removes generated files, including the compiled library in the source tree. Run `make` again before importing the package from the repository directory.

```bash
make clean
```

## License

This project is licensed under the MIT License. See [LICENSE](LICENSE) for details.