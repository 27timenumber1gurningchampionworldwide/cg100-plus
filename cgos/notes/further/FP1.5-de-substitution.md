ref: edexcel FP1 3.2
boards: edexcel
group: FP1: Differential Equations, Numerical
option: edexcel FP1
find: differential equation reducible by a substitution y = vx homogeneous bernoulli z = 1/y x = e^u euler cauchy transform the differential equation
find: show that the substitution transforms the differential equation into, hence find the general solution

# DE by a Substitution

The question gives the substitution. Three jobs: change the **derivatives**, solve the easier equation, change **back**.

## The derivatives
find: dy/dx when y = vx, d2y/dx2 with x = e^u

| Substitution | dy/dx |
|---|---|
| y = vx | v + x dv/dx |
| z = 1/y | y = 1/z: −(1/z²) dz/dx |
| z = y² | (1/(2y)) dz/dx |
| v = x + y | dv/dx − 1 |
| x = e^u | (1/x) dy/du |

For x = e^u also **x² d²y/dx² = d²y/du² − dy/du**.
! x = e^u: y″ isn't just (1/x²)d²y/du². Differentiate (1/x)dy/du as a product.

## y = vx
find: homogeneous equation

xy dy/dx = x² + y²
1. dy/dx = x/y + y/x = 1/v + v
2. v + x dv/dx = 1/v + v, so v dv/dx = 1/x
3. ½v² = ln x + c (x > 0)
4. v = y/x: **y² = 2x²(ln x + c)**

## z = 1/y
find: bernoulli equation

dy/dx + y = xy²
1. −(1/z²) dz/dx + 1/z = x/z²
2. × (−z²): dz/dx − z = −x, integrating factor e^(−x)
3. z = x + 1 + Ce^x
4. **y = 1/(x + 1 + Ce^x)**

## x = e^u
find: x^2 y'' + a x y' + b y

x²y″ − 2xy′ + 2y = 0
1. d²y/du² − dy/du − 2 dy/du + 2y = 0
2. m² − 3m + 2 = 0: m = 1, 2
3. y = Ae^u + Be^(2u) = **Ax + Bx²**
+ End in the letters of the question: no v, z or u left.

## Go on
[Work one out](solve:Further: DE by a Substitution)
[Integrating factor](note:I1)
[Second order](note:I2)
