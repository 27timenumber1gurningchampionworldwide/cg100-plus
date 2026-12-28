ref: aqa I5, edexcel 9.5, ocr 4.10e, mei Pc13
group: Differential Equations
find: particular integral complementary function non-homogeneous trial function f(x) polynomial exponential trigonometric mei Pc14 undetermined coefficients
find: find the general solution of d2y/dx2 - 3 dy/dx + 2y = , find a particular integral

# Particular Integrals

**y = complementary function + particular integral.** Guess a PI of the same kind as f(x), put it in, compare.
| f(x) | Try |
|---|---|
| number | p |
| ax + b | px + q |
| ax² + bx + c | px² + qx + r |
| ae^(kx) | pe^(kx) |
| a cos kx, or a sin kx | p cos kx + q sin kx |

**Already in the complementary function? Multiply by x** (by x² if x times it is there too).

## Method
1. Solve with 0 on the right: the CF.
2. Choose the PI from the table. Check it is not in the CF.
3. Differentiate it twice, put it in, compare.
4. y = CF + PI.
5. **Only now** use the conditions to find A and B.
! Finding A and B from the CF alone.

## Worked example
y″ − 3y′ + 2y = 4e³ˣ, y = 4 and y′ = 9 at x = 0
1. CF: λ = 1, 2: Aeˣ + Be²ˣ
2. PI: pe³ˣ: 9p − 9p + 2p = 4, p = 2
3. y = Aeˣ + Be²ˣ + 2e³ˣ
4. A + B + 2 = 4 and A + 2B + 6 = 9: A = B = 1
5. **y = eˣ + e²ˣ + 2e³ˣ**

## When it is in the CF
find: multiply by x, trial solution fails

| Equation | Try | PI |
|---|---|---|
| y″ − 3y′ + 2y = eˣ | pxeˣ | −xeˣ |
| y″ + 4y = cos 2x | x(p cos 2x + q sin 2x) | ¼x sin 2x |
| y″ + 3y′ = 6 | px | 2x |

The sign that you missed it: everything cancels and leaves 0 = something.

## Go on
[Work one out](solve:Further: Differential Equation)
[Complementary functions](note:I2)
