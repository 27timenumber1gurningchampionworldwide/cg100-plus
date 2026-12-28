ref: aqa H5, edexcel 8.5, ocr 4.08h, mei Pa8
group: Hyperbolic Functions
find: integral 1/sqrt(x^2+a^2) 1/sqrt(x^2-a^2) hyperbolic substitution arsinh arcosh complete the square x = a sinh u
find: use the substitution x = sinh u, show that the integral is ln

# Integrals with x² ± a²

| f(x) | ∫f(x) dx |
|---|---|
| 1/√(x² + a²) | arsinh(x/a) |
| 1/√(x² − a²), x > a | arcosh(x/a) |
| 1/(a² − x²) | (1/a) artanh(x/a) |

@ aqa edexcel
Given, also as logarithms.
@ ocr mei
The two with roots are given, also as logarithms. The third is not: use partial fractions.
@ all
The minus on x² **under a root** is arcsin; a² + x² **without** a root is arctan.

## Examples
find: complete the square, exact value as a logarithm

1. ∫₀⁴ 1/√(x² + 9) dx = arsinh(4/3) = ln(4/3 + 5/3) = **ln 3**
2. x² + 4x + 13 = (x + 2)² + 9, so ∫1/√(x² + 4x + 13) dx = **arsinh((x + 2)/3)** + c
3. 1/√(4x² − 1) = ½ × 1/√(x² − ¼): **½ arcosh 2x** + c
! Forgetting the ½ when there is a number in front of x².
+ (x + 5)/√(x² + 9) splits: √(x² + 9) + 5 arsinh(x/3) + c.

## Substitutions
find: which substitution hyperbolic, integrate sqrt(x^2+1)

| You see | Put | Because |
|---|---|---|
| √(x² + a²) | x = a sinh u | sinh²u + 1 = cosh²u |
| √(x² − a²) | x = a cosh u | cosh²u − 1 = sinh²u |

∫√(x² + 1) dx: x = sinh u, dx = cosh u du
1. = ∫cosh²u du = ½∫(cosh 2u + 1) du
2. = ¼ sinh 2u + ½u = ½ sinh u cosh u + ½u
3. = **½x√(x² + 1) + ½ arsinh x + c**
+ Change the limits to u, or go back to x. Not both.

## Go on
[Work one out](solve:Further: Integral, Mean, Volume)
[arcsin and arctan](note:E5)
[Inverses as logs](note:H3)
