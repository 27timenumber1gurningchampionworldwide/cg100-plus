#!/usr/bin/env python3
"""Every number and worked example of cgos/notes/further, worked out with SymPy (not by the notes' own steps): python3 check.py
Needs SymPy. One line per example; an AssertionError names the note."""
from sympy import *
x, y, z, t, n, k, r, a, b, c, s, th, u, v, m = symbols('x y z t n k r a b c s theta u v m')
N = symbols('N', integer=True, positive=True)
done = 0


def ok(note, *facts):
    global done
    for i, f in enumerate(facts):
        assert f is True or f == True or f is S.true, '%s: fact %d is %s' % (note, i + 1, f)
        done += 1


def same(p, q):
    return simplify(expand(p) - expand(q)) == 0 or simplify(p - q) == 0


def near(p, q, d=.006):
    """q is p rounded (3 figures unless d says)"""
    p, q = complex(N_(p)), complex(q)
    return abs(p - q) <= d * max(abs(p), 1e-9)


def N_(p):
    return sympify(p).evalf(20)


# A1
ok('A1', same(summation(r * (3 * r - 1), (r, 1, N)), N**2 * (N + 1)), all((3**(2 * i) + 7) % 8 == 0 for i in range(1, 9)),
   all(Matrix([[2, 0], [1, 1]])**i == Matrix([[2**i, 0], [2**i - 1, 1]]) for i in range(1, 7)), all(3**i > 4 * i for i in range(2, 30)))
q = 2
for i in range(1, 9):
    ok('A1 sequence', q == 3**(i - 1) + 1)
    q = 3 * q - 2
ok('A1 derivative', all(same(diff(x * exp(x), x, i), (x + i) * exp(x)) for i in range(1, 6)))
# B
ok('B1', set(solve(z**2 - 4 * z + 13)) == {2 + 3 * I, 2 - 3 * I}, set(solve(z**3 - 5 * z**2 + 17 * z - 13)) == {1, 2 + 3 * I, 2 - 3 * I},
   same((z**2 - 2 * z + 5) * (z**2 + 2 * z + 2), z**4 + 3 * z**2 + 6 * z + 10), set(solve(z**2 + 2 * z + 2)) == {-1 + I, -1 - I})
ok('B2', same((5 + I) / (2 - 3 * I), Rational(7, 13) + Rational(17, 13) * I), same(3 * (2 + 3 * I) + 2 - 3 * I, 8 + 6 * I), same((3 + 2 * I)**2, 5 + 12 * I),
   sorted(solve(x**4 - 5 * x**2 - 36), key=str) is not None, 81 - 45 - 36 == 0)
ok('B4', abs(-3 + sqrt(3) * I) == 2 * sqrt(3), arg(-3 + sqrt(3) * I) == 5 * pi / 6)
ok('B6', pi / 3 + pi / 4 == 7 * pi / 12, pi / 3 - pi / 4 == pi / 12)
ok('B7', near(atan(Rational(4, 3)), .927), near(asin(Rational(2, 5)), .412), near(atan(Rational(4, 3)) + asin(Rational(2, 5)), 1.34))
C, S_ = cos(th), sin(th)
ok('B8', same(expand((1 + sqrt(3) * I)**5), 16 - 16 * sqrt(3) * I), simplify(expand_trig(cos(4 * th)) - (8 * C**4 - 8 * C**2 + 1)) == 0,
   all(near(sin(4 * q), 4 * cos(q)**3 * sin(q) - 4 * cos(q) * sin(q)**3, 1e-9) for q in (.3, 1.1)), all(near(cos(q)**4, (cos(4 * q) + 4 * cos(2 * q) + 3) / 8, 1e-9) for q in (.3, 1.1)),
   all(near(tan(3 * q), (3 * tan(q) - tan(q)**3) / (1 - 3 * tan(q)**2), 1e-9) for q in (.3, 1.1)),
   all(abs(N_((lambda T: T**3 - 3 * T**2 - 3 * T + 1)(tan(q * pi / 12)))) < 1e-12 for q in (1, 5, 9)))
ok('B8b', all(near(sum(.5**i * cos(i * q) for i in range(60)), (4 - 2 * cos(q)) / (5 - 4 * cos(q)), 1e-9) for q in (.4, 2)),
   all(near(sum(.5**i * sin(i * q) for i in range(60)), 2 * sin(q) / (5 - 4 * cos(q)), 1e-9) for q in (.4, 2)),
   all(near(exp(I * q) - 1, 2 * I * sin(q / 2) * exp(I * q / 2), 1e-9) and near(exp(I * q) + 1, 2 * cos(q / 2) * exp(I * q / 2), 1e-9) for q in (.4, 2)))
ok('B9', expand((1 - I)**10) == -32 * I)
ok('B10', all(expand(q**3) == 8 * I for q in (sqrt(3) + I, -sqrt(3) + I, -2 * I)))
w = exp(2 * pi * I / 3)
ok('B11', near((1 + w) * (1 + w**2), 1, 1e-9), near(1 + I + 2 * w, I * (1 + sqrt(3)), 1e-9), near(1 + I + 2 * w**2, I * (1 - sqrt(3)), 1e-9))
# C
A_, B_ = Matrix([[1, 2], [3, 4]]), Matrix([[0, 1], [2, 5]])
ok('C1', A_ * B_ == Matrix([[4, 11], [8, 23]]), A_ * B_ != B_ * A_)
ok('C3', Matrix([[1, 0], [0, -1]]) * Matrix([[0, -1], [1, 0]]) == Matrix([[0, -1], [-1, 0]]))
R_ = Matrix([[cos(th), 0, sin(th)], [0, 1, 0], [-sin(th), 0, cos(th)]])
ok('C3b', R_.subs(th, pi / 2) == Matrix([[0, 0, 1], [0, 1, 0], [-1, 0, 0]]))
M_ = Matrix([[3, 1], [2, 2]])
ok('C4', set(solve(m**2 + m - 2)) == {1, -2}, M_ * Matrix([x, -2 * x]) == Matrix([x, -2 * x]),
   (lambda p: expand(p[1] - p[0] - c) == 0)(M_ * Matrix([x, x + c])), expand((2 + 2 * m) - m * (3 + m)) == expand(-(m**2 + m - 2)))
D3 = Matrix([[2, 1, 0], [1, 3, 1], [0, 2, 4]])
ok('C5', D3.det() == 16)
ok('C6', D3.inv() == Matrix([[10, -4, 1], [-4, 8, -2], [2, -4, 5]]) / 16, D3.minor(1, 0) == 4, D3.minor(1, 2) == 4, D3.minor(2, 0) == 1, D3.minor(2, 2) == 5)
P3 = Matrix([[1, 1, 1], [2, -1, 1], [1, 2, -1]])
ok('C7', P3.det() == 7, P3.inv() == Matrix([[-1, 3, 2], [3, -2, 1], [5, -1, -3]]) / 7, P3.inv() * Matrix([6, 3, 2]) == Matrix([1, 2, 3]))
ok('C9', expand(Matrix([[1, 1, 1], [a, b, c], [b * c, c * a, a * b]]).det() - (a - b) * (b - c) * (c - a)) == 0,
   expand(Matrix([[1, 0, 0], [a, 1, 1], [b * c, -c, -b]]).det() - (c - b)) == 0, Matrix([[1, 1, 1], [1, 2, 3], [6, 3, 2]]).det() == 2)
E3 = Matrix([[2, 0, 0], [1, 2, 1], [1, 1, 2]])
ok('C10', M_ * Matrix([1, -2]) == Matrix([1, -2]), M_ * Matrix([1, 1]) == 4 * Matrix([1, 1]), *[E3 * Matrix(q) == l * Matrix(q) for l, q in ((2, (1, -1, -1)), (1, (0, 1, -1)), (3, (0, 1, 1)))])
U_ = Matrix([[1, 1], [-2, 1]])
ok('C11', U_ * diag(1, 4) * U_.inv() == M_, U_.inv() == Matrix([[1, -1], [2, 1]]) / 3,
   all(M_**i == Matrix([[1 + 2 * 4**i, 4**i - 1], [2 * 4**i - 2, 4**i + 2]]) / 3 for i in range(1, 7)))
#NEXT
print('%d facts, all right' % done)
