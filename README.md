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

- Python 3.9 or later with pip
- NumPy 1.24 or later (installed automatically)
- GCC or another compatible C compiler
- GNU Make
- Python `pytest` package (only required for running tests)

## Installation

Clone the repository:

```bash
git clone --depth 1 https://github.com/Sverstad/Numerical
cd Numerical
```

The library can be built and installed using the provided Makefile.

To build the native C library and install the Python package:

```bash
make install
```

To build only the native C library:

```bash
make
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

## Examples

The examples below use the top-level `numerical` package. NumPy arrays are used for matrix and vector inputs.

### Bézier curves

`bezier()` evaluates cubic Bézier curves using the Bernstein or De Casteljau algorithm.

A cubic Bézier curve is defined by four control points $P_0,P_1,P_2,P_3$:

$$
P(t)=(1-t)^3P_0+3(1-t)^2tP_1
+3(1-t)t^2P_2+t^3P_3,
\qquad t\in[0,1].
$$

#### Bernstein algorithm

With `method="bernstein"`, the curve is expressed in the power basis:

$$
P(t)=a+bt+ct^2+dt^3,
$$

where

$$
\begin{aligned}
a &= P_0, \\
b &= 3(P_1-P_0), \\
c &= 3(P_2-P_1)-b, \\
d &= P_3-P_0-b-c.
\end{aligned}
$$

The polynomial is evaluated using Horner's method:

$$
P(t)=a+t(b+t(c+td)).
$$

#### De Casteljau algorithm

With `method="de_casteljau"`, the curve is evaluated through successive linear interpolations:

$$
\begin{aligned}
a &= P_0+t(P_1-P_0), \\
b &= P_1+t(P_2-P_1), \\
c &= P_2+t(P_3-P_2), \\
d &= a+t(b-a), \\
e &= b+t(c-b), \\
P(t) &= d+t(e-d).
\end{aligned}
$$

Both algorithms evaluate each coordinate independently at uniformly spaced parameter values

$$
t_j=\frac{j}{N-1},
\qquad j=0,\ldots,N-1,
$$

where $N\geq 2$ is the number of samples per segment. Both endpoints are included.

#### Examples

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

`first_derivative()` and `second_derivative()` approximate derivatives at a point using three-point central difference formulas.

The first derivative is approximated by

$$
f'(x)\approx
\frac{f(x+h)-f(x-h)}{2h}.
$$

The second derivative is approximated by

$$
f''(x)\approx
\frac{f(x+h)+f(x-h)-2f(x)}{h^2}.
$$

Both methods have a truncation error of $O(h^2)$ for sufficiently smooth functions.

The evaluation point $x$ and step size $h$ must be finite, and $h$ must be positive. A non-finite result causes a numerical failure.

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

$$
d_1=D(h/2), \qquad d_2=D(h).
$$

`richardson()` assumes a leading error term proportional to $h^2$ and computes

$$
R=\frac{4d_1-d_2}{3}.
$$

`romberg()` generalizes this formula to a leading error term proportional to $h^{2k}$:

$$
R_k=\frac{4^kd_1-d_2}{4^k-1}.
$$

Both approximations must be finite, and $k$ must be a positive integer. Richardson extrapolation is equivalent to Romberg extrapolation with $k=1$.

If the error admits an expansion in even powers of $h$, the extrapolation improves the error order from $O(h^{2k})$ to $O(h^{2k+2})$.

Both functions perform a single extrapolation step.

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

`interpolation()` constructs an interpolating polynomial from $n$ distinct nodes $x_0,\ldots,x_{n-1}$ and their corresponding values $y_0,\ldots,y_{n-1}$.

The resulting polynomial $P$ has degree at most $n-1$ and satisfies

$$
P(x_i)=y_i, \qquad i=0,\ldots,n-1.
$$

#### Lagrange interpolation

The Lagrange interpolating polynomial is given by

$$
P(t)=\sum_{i=0}^{n-1}y_iL_i(t),
$$

where the basis polynomials are

$$
L_i(t)=
\prod_{\substack{j=0 \\ j\neq i}}^{n-1}
\frac{t-x_j}{x_i-x_j}.
$$

#### Newton interpolation

The Newton interpolating polynomial is given by

$$
P(t)=
\sum_{i=0}^{n-1}c_i
\prod_{j=0}^{i-1}(t-x_j),
$$

where the coefficients are obtained from divided differences:

$$
c_i=f[x_0,\ldots,x_i].
$$

The divided differences are defined by

$$
f[x_i]=y_i
$$

and

$$
f[x_i,\ldots,x_{i+k}]=
\frac{
    f[x_{i+1},\ldots,x_{i+k}]
    -f[x_i,\ldots,x_{i+k-1}]
}{
    x_{i+k}-x_i
}.
$$

The implementation computes the coefficients in place and evaluates the polynomial using nested multiplication:

$$
\begin{aligned}
p_{n-1}(t)&=c_{n-1}, \\
p_i(t)&=c_i+(t-x_i)p_{i+1}(t), \\
P(t)&=p_0(t),
\end{aligned}
$$

where $i=n-2,\ldots,0$.

The direct Lagrange implementation requires $O(n^2)$ operations per evaluation point. Newton interpolation requires $O(n^2)$ operations to compute the coefficients, but only $O(n)$ operations per evaluation point, making it more efficient when evaluating the polynomial at many points.

#### Evaluation

Both methods evaluate the interpolating polynomial at uniformly spaced points:

$$
t_j=x_0+j\frac{x_{n-1}-x_0}{N-1},
\qquad j=0,\ldots,N-1,
$$

where $N\geq 2$ is the number of samples.

The interpolation nodes must be distinct. Supply the nodes in ascending order to evaluate the polynomial over the entire interpolation interval.

For a sufficiently smooth function $f$, the interpolation error is given by

$$
f(t)-P(t)=
\frac{f^{(n)}(\xi)}{n!}
\prod_{i=0}^{n-1}(t-x_i),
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

`chebyshev_nodes()` generates the roots of the Chebyshev polynomial of degree $n$, mapped onto the interval $(a,b)$:

$$
x_i=
\frac{a+b}{2}
+
\frac{b-a}{2}
\cos\left(
    \frac{(2(n-i)-1)\pi}{2n}
\right),
$$

where $i=0,\ldots,n-1$.

The nodes are returned in ascending order and lie strictly inside the specified interval in exact arithmetic. The interval must satisfy $a<b$, and $n$ must be positive.

Chebyshev nodes minimize the maximum magnitude of the nodal product over the specified interval and can reduce oscillations associated with high-degree polynomial interpolation at uniformly spaced nodes (Runge's phenomenon).

When Chebyshev nodes are used with `interpolation()`, the evaluation interval is determined by the first and last nodes, rather than the endpoints used to generate them.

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

`lu()` computes the LU decomposition of a square matrix $A\in\mathbb{R}^{n\times n}$ using Gaussian elimination with partial pivoting:

$$
PA=LU,
$$

where $P$ is a permutation matrix, $L$ is a lower-triangular matrix with unit diagonal, and $U$ is an upper-triangular matrix.

At each elimination step $k$, the pivot row is selected as

$$
p=\underset{k\leq i\leq n-1}{\mathrm{arg\,max}}\left|U_{ik}\right|.
$$

After applying the row permutation, the elimination multipliers are computed as

$$
L_{ik}=\frac{U_{ik}}{U_{kk}},
\qquad i=k+1,\ldots,n-1.
$$

The remaining entries are updated according to

$$
U_{ij}\leftarrow U_{ij}-L_{ik}U_{kj},
\qquad i,j=k+1,\ldots,n-1,
$$

and the entries below the pivot are set to zero.

The function returns `L`, `U`, and a permutation vector `perm` rather than an explicit permutation matrix. The permutation satisfies

$$
(PA)_{ij}=A_{\mathrm{perm}[i],j}.
$$

The input matrix must be non-empty, square, and contain only finite values. A zero pivot results in a numerical failure.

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

The following example demonstrates row pivoting and verifies the permutation convention:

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

$$
Ax=b
$$

using LU decomposition with partial pivoting.

Given the factorization $PA=LU$, the system is solved in two stages:

$$
Ly=Pb,
$$

$$
Ux=y.
$$

Forward substitution computes

$$
y_i=
\frac{
    (Pb)_i-\displaystyle\sum_{j=0}^{i-1}L_{ij}y_j
}{
    L_{ii}
},
$$

for $i=0,\ldots,n-1$.

Backward substitution computes

$$
x_i=
\frac{
    y_i-\displaystyle\sum_{j=i+1}^{n-1}U_{ij}x_j
}{
    U_{ii}
},
$$

for $i=n-1,\ldots,0$.

The matrix $A$ must be square and nonsingular, and $b$ must contain $n$ elements. All input values must be finite.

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

`qr()` computes the reduced QR decomposition of a matrix $A\in\mathbb{R}^{n\times m}$ using modified Gram–Schmidt orthogonalization:

$$
A=QR,
$$

where $Q\in\mathbb{R}^{n\times m}$ has orthonormal columns and $R\in\mathbb{R}^{m\times m}$ is upper triangular.

In exact arithmetic,

$$
Q^TQ=I_m.
$$

Let $a_j$ and $q_j$ denote the columns of $A$ and $Q$, respectively. For each column $j=0,\ldots,m-1$, the working vector is initialized as

$$
v=a_j.
$$

For each previously computed basis vector $i=0,\ldots,j-1$, the projection coefficient is computed and the corresponding component is removed:

$$
\begin{aligned}
R_{ij}&=q_i^Tv, \\
v&\leftarrow v-R_{ij}q_i.
\end{aligned}
$$

The remaining vector is normalized:

$$
\begin{aligned}
R_{jj}&=\|v\|_2, \\
q_j&=\frac{v}{R_{jj}}.
\end{aligned}
$$

Unlike classical Gram–Schmidt, modified Gram–Schmidt computes each projection using the updated working vector. This generally improves numerical stability and reduces the loss of orthogonality in floating-point arithmetic.

The implementation uses the rank-deficiency tolerance

$$
\tau=
\varepsilon_{\mathrm{mach}}n
\max_{0\leq j\leq m-1}\lVert a_j\rVert_2,
$$

where $\varepsilon_{\mathrm{mach}}$ is the machine epsilon for double-precision floating-point arithmetic.

A numerical failure is reported if

$$
R_{jj}\leq\tau.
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

The decomposition can be verified by checking both reconstruction and column orthogonality:

```python
print(np.allclose(Q @ R, A))                   # True
print(np.allclose(Q.T @ Q, np.eye(A.shape[1])))  # True
```

#### Singular value decomposition

`svd()` computes the reduced singular value decomposition of a matrix $A\in\mathbb{R}^{n\times m}$ using the one-sided Jacobi method:

$$
A=U\Sigma V^T,
$$

where $r=\min(n,m)$ and

$$
\begin{aligned}
U&\in\mathbb{R}^{n\times r}, \\
\Sigma&\in\mathbb{R}^{r\times r}, \\
V&\in\mathbb{R}^{m\times r}.
\end{aligned}
$$

The columns of $U$ and $V$ are orthonormal in exact arithmetic:

$$
U^TU=V^TV=I_r.
$$

The diagonal entries of $\Sigma$ are the singular values, ordered such that

$$
\sigma_0\geq\sigma_1\geq\cdots
\geq\sigma_{r-1}\geq 0.
$$

The function returns `U`, a one-dimensional array `sigma` containing the singular values, and `V`, rather than $V^T$.

##### One-sided Jacobi method

For $n\geq m$, the working matrices are initialized as

$$
B=A, \qquad V=I_m.
$$

For each pair of columns $b_p$ and $b_q$ of $B$, the following quantities are computed:

$$
\begin{aligned}
\alpha&=b_p^Tb_p, \\
\beta&=b_q^Tb_q, \\
\gamma&=b_p^Tb_q.
\end{aligned}
$$

Pairs for which either computed squared column norm is zero are skipped. A rotation is also skipped if

$$
\frac{|\gamma|}{\sqrt{\alpha}\sqrt{\beta}}
\leq\varepsilon_{\mathrm{mach}},
$$

where $\varepsilon_{\mathrm{mach}}$ is the machine epsilon for double-precision floating-point arithmetic.

Otherwise, the Jacobi rotation parameters are computed as

$$
\begin{aligned}
\tau&=\frac{\beta-\alpha}{2\gamma}, \\
t&=\frac{\mathrm{copysign}(1,\tau)}
{| \tau |+\sqrt{1+\tau^2}}, \\
c&=\frac{1}{\sqrt{1+t^2}}, \\
s&=ct.
\end{aligned}
$$

The columns are rotated simultaneously according to

$$
\begin{aligned}
b_p&\leftarrow cb_p-sb_q, \\
b_q&\leftarrow sb_p+cb_q.
\end{aligned}
$$

The same rotation is applied to the corresponding columns of $V$.

A sweep consists of processing every distinct pair of columns. Sweeps continue until a complete sweep requires no rotations. A numerical failure is reported if convergence is not achieved within `max_sweeps` sweeps.

##### Construction of the singular vectors

After convergence, the singular values are computed as the Euclidean norms of the columns of $B$:

$$
\sigma_j=\|b_j\|_2.
$$

The singular values and corresponding columns of $B$ and $V$ are sorted in descending order of singular value.

For nonzero singular values, the left singular vectors are obtained by normalization:

$$
u_j=\frac{b_j}{\sigma_j}.
$$

For zero singular values, the remaining orthonormal columns are constructed from standard basis vectors using modified Gram–Schmidt orthogonalization.

For wide matrices ($n<m$), the decomposition is computed using $A^T$, and the roles of the left and right singular vectors are exchanged.

The input matrix must be non-empty and contain only finite values. The maximum number of sweeps must be positive.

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

The decomposition can be verified by checking reconstruction and the orthogonality of the singular vectors:

```python
r = len(sigma)

print(np.allclose(U @ np.diag(sigma) @ V.T, A))  # True
print(np.allclose(U.T @ U, np.eye(r)))           # True
print(np.allclose(V.T @ V, np.eye(r)))           # True
```

#### Least squares

`least_squares()` solves the linear least-squares problem

$$
\min_{x\in\mathbb{R}^m}\|Ax-b\|_2^2,
$$

where $A\in\mathbb{R}^{n\times m}$, $b\in\mathbb{R}^n$, and $n\geq m$.

Three methods are available: LU decomposition, QR decomposition, and singular value decomposition.

##### LU method

With `method="lu"`, the least-squares problem is solved by constructing the normal equations:

$$
A^TAx=A^Tb.
$$

The resulting square system is solved using LU decomposition with partial pivoting, followed by forward and backward substitution.

This method requires $A$ to have full column rank. Forming the normal equations squares the condition number in the Euclidean norm:

$$
\kappa_2(A^TA)=\kappa_2(A)^2.
$$

Consequently, this method may be less numerically accurate for ill-conditioned matrices.

##### QR method

With `method="qr"`, the reduced QR decomposition

$$
A=QR
$$

is used to reduce the least-squares problem to

$$
Rx=Q^Tb.
$$

The resulting upper-triangular system is solved using backward substitution.

This method requires $A$ to have full numerical column rank. Unlike the LU method, it does not explicitly form $A^TA$, avoiding the associated squaring of the condition number.

##### SVD method

With `method="svd"`, the singular value decomposition

$$
A=U\Sigma V^T
$$

is used to compute the solution through a tolerance-based pseudoinverse:

$$
x=V\Sigma^+U^Tb.
$$

The singular value tolerance is defined as

$$
\tau=\varepsilon_{\mathrm{mach}}n\sigma_0,
$$

where $\sigma_0$ is the largest singular value.

The diagonal entries of $\Sigma^+$ are computed as

$$
\sigma_i^+=
\begin{cases}
1/\sigma_i, & \sigma_i>\tau, \\
0, & \sigma_i\leq\tau.
\end{cases}
$$

The solution is computed in three stages:

$$
\begin{aligned}
y&=U^Tb, \\
z&=\Sigma^+y, \\
x&=Vz.
\end{aligned}
$$

Unlike the LU and QR methods, the SVD method can handle rank-deficient matrices.

For rank-deficient systems, the pseudoinverse gives the minimum-norm least-squares solution in exact arithmetic when all nonzero singular values are retained. Discarding small but nonzero singular values instead gives a truncated SVD solution.

The internal SVD computation uses a maximum of 100 sweeps.

##### Method comparison

| Method | Full column rank required | Time complexity |
| --- | --- | --- |
| LU | Yes | $O(nm^2+m^3)$ |
| QR | Yes | $O(nm^2)$ |
| SVD | No | $O(Snm^2)$ for Jacobi iteration |

Here, $S$ denotes the number of Jacobi sweeps performed.

LU is suitable for well-conditioned, full-rank problems. QR avoids forming the normal equations and is generally a better choice for full-rank least-squares problems. SVD is particularly useful for ill-conditioned or rank-deficient problems, but generally requires more computational work.

All three methods require $n\geq m\geq 1$ and finite input values.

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

The SVD method can also solve rank-deficient least-squares problems:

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

The columns of $A$ are linearly dependent, so the solution is not unique. The SVD method returns the minimum-norm solution, subject to the singular value tolerance.

### Ordinary differential equations

`ode()` solves initial value problems of the form

$$
\frac{dy}{dt}=f(t,y), \qquad y(a)=y_0,
$$

where $y\in\mathbb{R}^n$ and $f:\mathbb{R}\times\mathbb{R}^n\to\mathbb{R}^n$.

Two fixed-step methods are available: Euler's method and the classical fourth-order Runge–Kutta method.

For $N$ samples, the step size is defined as

$$
h=\frac{b-a}{N-1},
$$

and the solution is evaluated at

$$
t_i=a+ih, \qquad i=0,\ldots,N-1.
$$

The initial condition is included in the returned solution, so $N$ samples correspond to $N-1$ integration steps.

#### Euler's method

With `method="euler"`, the solution is advanced using

$$
y_{i+1}=y_i+hf(t_i,y_i).
$$

Euler's method requires one evaluation of $f$ per integration step. Its local truncation error is $O(h^2)$ and its global error is $O(h)$.

#### Fourth-order Runge–Kutta method

With `method="rk4"`, four intermediate slopes are computed at each integration step:

$$
\begin{aligned}
k_1&=f(t_i,y_i), \\
k_2&=f\left(t_i+\frac{h}{2},
             y_i+\frac{h}{2}k_1\right), \\
k_3&=f\left(t_i+\frac{h}{2},
             y_i+\frac{h}{2}k_2\right), \\
k_4&=f(t_i+h,y_i+hk_3).
\end{aligned}
$$

The solution is advanced using the weighted average of these slopes:

$$
y_{i+1}=y_i+
\frac{h}{6}(k_1+2k_2+2k_3+k_4).
$$

RK4 requires four evaluations of $f$ per integration step. Its local truncation error is $O(h^5)$ and its global error is $O(h^4)$.

#### Method comparison

| Method | Evaluations per step | Local truncation error | Global error |
| --- | --- | --- | --- |
| Euler | 1 | $O(h^2)$ | $O(h)$ |
| RK4 | 4 | $O(h^5)$ | $O(h^4)$ |

The local truncation error refers to the one-step error starting from the exact solution. These error orders assume sufficient smoothness and the usual convergence conditions.

Both methods are explicit and use a fixed step size. Neither method provides adaptive step-size control. The step size must be chosen with both accuracy and numerical stability in mind.

#### Example

The following example solves the initial value problem

$$
y'=-y, \qquad y(0)=1,
$$

whose analytical solution is

$$
y(t)=e^{-t}.
$$

The returned array has one row per sample and one column per component of the solution. The initial condition must contain at least one component, and `samples` must be at least 2.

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

`quadrature()` approximates the definite integral

$$
I=\int_a^b f(x)\,dx
$$

using the composite trapezoidal rule or the composite Simpson's rule.

The integration interval is divided into $n$ subintervals of equal step size

$$
h=\frac{b-a}{n},
$$

with evaluation points

$$
x_i=a+ih, \qquad i=0,\ldots,n.
$$

Both methods evaluate the integrand at $n+1$ points.

#### Trapezoidal rule

With `method="trapez"`, the integral is approximated using the composite trapezoidal rule:

$$
T_n=h\left[
\frac{f(a)+f(b)}{2}
+\sum_{i=1}^{n-1}f(x_i)
\right].
$$

The method approximates the integrand by a linear polynomial on each subinterval.

For sufficiently smooth functions, the discretization error is $O(h^2)$. The trapezoidal rule is exact for polynomials of degree at most 1 in exact arithmetic.

For $a<b$ and $f\in C^2([a,b])$, the error is given by

$$
I-T_n=-\frac{b-a}{12}h^2f''(\xi),
$$

for some $\xi\in(a,b)$.

#### Simpson's rule

With `method="simpsons"`, the integral is approximated using the composite Simpson's rule:

$$
S_n=\frac{h}{3}\left[
f(a)+f(b)
+4\sum_{i=1}^{n/2}f(x_{2i-1})
+2\sum_{i=1}^{n/2-1}f(x_{2i})
\right].
$$

The method approximates the integrand by a quadratic polynomial over each pair of consecutive subintervals.

For sufficiently smooth functions, the discretization error is $O(h^4)$. Simpson's rule is exact for polynomials of degree at most 3 in exact arithmetic.

For $a<b$ and $f\in C^4([a,b])$, the error is given by

$$
I-S_n=-\frac{b-a}{180}h^4f^{(4)}(\xi),
$$

for some $\xi\in(a,b)$.

The number of subintervals must be positive for both methods and even for Simpson's rule.

Composite Simpson's rule can also be expressed as Richardson extrapolation of two trapezoidal estimates:

$$
S_{2n}=\frac{4T_{2n}-T_n}{3}.
$$

Both methods use a fixed number of uniformly spaced subintervals and do not provide adaptive quadrature or automatic error estimates.

#### Example

The following example approximates the integral

$$
\int_0^1 x^2\,dx=\frac{1}{3}.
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
| --- | --- |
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

For a method with a nonzero leading error term of order $O(h^p)$, halving the step size asymptotically reduces the magnitude of the leading discretization error by a factor of $2^p$:

$$
E(h)\approx Ch^p,
\qquad
E(h/2)\approx\frac{E(h)}{2^p}.
$$

This relationship holds when the leading error term dominates and floating-point errors are negligible.

### Floating-point arithmetic

The native implementations use double-precision floating-point arithmetic, with machine epsilon approximately

$$
\varepsilon_{\mathrm{mach}}
\approx 2.22\times 10^{-16}.
$$

Reducing the step size does not necessarily improve accuracy indefinitely. Rounding errors and cancellation may eventually dominate the discretization error, particularly in numerical differentiation.

For polynomial interpolation, accuracy depends on the interpolated function, polynomial degree, and distribution of interpolation nodes.

For linear algebra methods, accuracy depends on the conditioning of the input matrix and the numerical stability of the chosen algorithm.

A successful computation does not guarantee that the returned result is numerically accurate.

## Error handling

The Python interface uses `NumericalError` for errors reported by native numerical routines.

Invalid arguments passed to the Python interface raise standard Python exceptions, including `TypeError` and `ValueError`.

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

## License

This project is licensed under the MIT License. See [LICENSE](LICENSE) for details.