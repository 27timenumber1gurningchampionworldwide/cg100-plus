ref: aqa E5, edexcel 5.5, ocr 4.08g, mei Pc5
group: Further Calculus
find: inverse trigonometric functions differentiate arcsin arccos arctan sin^-1 cos^-1 tan^-1 derivative integral 1/sqrt(a^2-x^2) 1/(a^2+x^2) trigonometric substitution completing the square
find: aqa E6, edexcel 5.6, ocr 4.08h, mei Pc6, use the substitution x = a sin theta, show that the derivative of arcsin x is

# Inverse Trig Calculus

| y | dy/dx |
|---|---|
| arcsin x | 1/√(1 − x²) |
| arccos x | −1/√(1 − x²) |
| arctan x | 1/(1 + x²) |

| f(x) | ∫f(x) dx |
|---|---|
| 1/√(a² − x²) | arcsin(x/a) |
| 1/(a² + x²) | (1/a) arctan(x/a) |

@ aqa ocr mei
All five are **given**.
@ all

## Prove a derivative
find: derive the derivative of arcsin x, arctan x

1. y = arcsin x, so sin y = x
2. cos y × dy/dx = 1
3. dy/dx = 1/cos y, and cos²y = 1 − sin²y = 1 − x²
4. −π/2 ≤ y ≤ π/2, so cos y ≥ 0: take **+√(1 − x²)**
+ Step 4 is the mark people lose: say why it is the positive root.
For arctan: tan y = x, sec²y dy/dx = 1, and sec²y = 1 + x².

## Chain rule
find: differentiate arcsin 3x, arctan(x^2)

arctan(x²): 1/(1 + x⁴) × 2x. arcsin 3x: 3/√(1 − 9x²).

## Integrals
find: integrate by completing the square, number in front of x^2

**Number before x²:** 1/(4x² + 9) = ¼ × 1/(x² + 9/4), so ¼ × (2/3) arctan(2x/3) = **⅙ arctan(2x/3)** + c
**Complete the square:** 5 − 4x − x² = 9 − (x + 2)², so
∫1/√(5 − 4x − x²) dx = **arcsin((x + 2)/3)** + c
**Split the top:** (2x + 5)/(x² + 9) gives ln(x² + 9) + (5/3) arctan(x/3) + c
! Dividing by a for arcsin. Only arctan has 1/a.

**By parts,** with 1 as the other factor:
∫arctan x dx = x arctan x − ½ ln(1 + x²) + c
∫arcsin x dx = x arcsin x + √(1 − x²) + c
"Hence" after a derivative: d/dx(x² arctan x) = 2x arctan x + x²/(1 + x²), so ∫2x arctan x dx = x² arctan x − ∫x²/(1 + x²) dx = **x² arctan x − x + arctan x** + c

## Substitutions
find: which substitution, x = a sin theta, x = a tan theta

| You see | Put | Because |
|---|---|---|
| √(a² − x²) | x = a sin θ | 1 − sin²θ = cos²θ |
| a² + x² | x = a tan θ | 1 + tan²θ = sec²θ |

∫√(4 − x²) dx from 0 to 2: x = 2 sin θ, dx = 2 cos θ dθ, limits 0 to π/2.
= ∫4 cos²θ dθ = ∫2(1 + cos 2θ) dθ = **π** (a quarter of a circle of radius 2)

## Go on
[Integrals](solve:Further: Integral, Mean, Volume)
[With x² − a²](note:H5)
