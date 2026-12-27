ref: aqa I2, edexcel 9.4, ocr 4.10d, mei Pc11
group: Differential Equations
find: second order differential equation auxiliary equation complementary function homogeneous constant coefficients general solution aqa I4 I6 edexcel 9.2 9.6 ocr 4.10a mei Pc7 Pc12
find: find the general solution of d2y/dx2 + a dy/dx + b y = 0

# Second Order Equations

For y″ + ay′ + by = 0 solve the **auxiliary equation** λ² + aλ + b = 0. Its roots tell you the solution:
| Discriminant | Roots | y = |
|---|---|---|
| > 0 | α, β | Ae^(αx) + Be^(βx) |
| = 0 | α twice | (A + Bx)e^(αx) |
| < 0 | p ± qi | eᵖˣ(A cos qx + B sin qx) |

## Worked examples
| Equation | λ | y = |
|---|---|---|
| y″ − 3y′ + 2y = 0 | 1, 2 | Aeˣ + Be²ˣ |
| y″ + 6y′ + 9y = 0 | −3 | (A + Bx)e⁻³ˣ |
| y″ + 4y′ + 13y = 0 | −2 ± 3i | e⁻²ˣ(A cos 3x + B sin 3x) |
| y″ + 9y = 0 | ±3i | A cos 3x + B sin 3x |

! p and q swapped: the **real** part goes into e.
! Leaving out x in the equal-root case.

## Why it works
find: explain why the solution is Ae^(lambda x)

Try $y=e^(λx)$. Then y′ = λy and y″ = λ²y, so (λ² + aλ + b)y = 0. As y is never 0, the bracket is: that is the auxiliary equation.

## General and particular
find: difference between general solution and particular solution, boundary conditions

**General:** two constants, A and B (as many as the order).
**Particular:** A and B found from **two** conditions, such as y and y′ at x = 0. Differentiate first, then put the values in.

## Right side not 0?
y = **complementary function** (this one) + a **particular integral**.
[Particular integrals](note:I5)

## Go on
[Work one out](solve:Further: Differential Equation)
[Oscillations](note:I7)
