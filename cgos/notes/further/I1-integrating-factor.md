ref: aqa I1, edexcel 9.1, ocr 4.10c, mei Pc8
group: Differential Equations
find: integrating factor first order linear differential equation dy/dx + P(x) y = Q(x) general solution particular solution mei Pc9 Pc10 IF method
find: solve the differential equation given that y = when x =, find the general solution

# Integrating Factor

For **dy/dx + P(x)y = Q(x)** multiply everything by
$$I=e^(∫P*dx)$$ learn
Then the left side is the derivative of **Iy**, so Iy = ∫IQ dx.

## Method
1. Divide until dy/dx stands alone. Read off P with its **sign**.
2. I = e^(∫P dx). No + c here.
3. Write d/dx(Iy) = IQ
4. Integrate the right side, **+ c**.
5. Divide by I. Every term, also c.
6. Put the given values in for c.

## Worked example
x dy/dx + 2y = x², y = 1 at x = 1
1. ÷ x: dy/dx + (2/x)y = x
2. I = e^(2 ln x) = x²
3. d/dx(x²y) = x³
4. x²y = x⁴/4 + c
5. y = x²/4 + c/x²
6. 1 = ¼ + c: **y = x²/4 + 3/(4x²)**
! e^(2 ln x) is x², not 2x: bring the 2 inside, ln x².
! + c added at the end, after dividing. It becomes c/x².

## Useful factors
find: integrating factor sec x, cos x, e^(ln)

| P | I |
|---|---|
| k | e^(kx) |
| n/x | xⁿ |
| −1/x | 1/x |
| tan x | sec x |
| cot x | sin x |
| 2x | e^(x²) |

## When is it the way?
find: which method to solve differential equation, separate variables

If you can write dy/dx = f(x)g(y), separate the variables. If it is **linear** in y (no y², no sin y) and not separable: integrating factor.

## Go on
[Work one out](solve:Further: Differential Equation)
[Second order](note:I2)
[Tanks and falling bodies](note:I3)
