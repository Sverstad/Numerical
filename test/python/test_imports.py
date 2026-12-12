import numerical



def test_public_api():
  expected = {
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
  }

  assert set(numerical.__all__) == expected



def test_public_symbols_are_accessible():
  for name in numerical.__all__:
    assert hasattr(numerical, name)
