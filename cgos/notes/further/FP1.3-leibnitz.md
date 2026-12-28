ref: edexcel FP1 2.3
boards: edexcel
group: FP1: Trigonometry, Calculus
option: edexcel FP1
find: Leibnitz's theorem Leibniz nth derivative of a product d^n y/dx^n binomial coefficients leibnitz
find: use Leibnitz's theorem to find the nth derivative, show that (1-x^2)y_(n+2) - (2n+1)xy_(n+1) - n^2 y_n = 0

# Leibnitz's Theorem

The nth derivative of a product, with the numbers of the binomial theorem:
(uv)ₙ = u vₙ + n u₁vₙ₋₁ + ½n(n − 1) u₂vₙ₋₂ + … + uₙv
uᵣ means: differentiated r times. The coefficients are ⁿCᵣ.

## Method
1. Take the factor that **dies** (x, x², …) as u: only a few terms are left.
2. Write v, vₙ, vₙ₋₁ …
3. Put them in, take out the common factor.

| v | nth derivative |
|---|---|
| e^(ax) | aⁿe^(ax) |
| sin ax | aⁿ sin(ax + ½nπ) |
| cos ax | aⁿ cos(ax + ½nπ) |

## Worked example
y = x²e^(3x). u = x²: u₁ = 2x, u₂ = 2, then 0.
1. yₙ = x² 3ⁿe^(3x) + n(2x) 3ⁿ⁻¹e^(3x) + ½n(n − 1)(2) 3ⁿ⁻²e^(3x)
2. **yₙ = 3ⁿ⁻²e^(3x)(9x² + 6nx + n(n − 1))**
+ Test with n = 1: 3⁻¹e^(3x)(9x² + 6x) = e^(3x)(3x² + 2x). Right.

## On an equation
find: differentiate the equation n times, recurrence between derivatives, maclaurin

(1 − x²)y″ − xy′ = 0, as for y = arcsin x. n times:
1. (1 − x²)yₙ₊₂ − 2nx yₙ₊₁ − n(n − 1)yₙ − xyₙ₊₁ − nyₙ = 0
2. **(1 − x²)yₙ₊₂ − (2n + 1)xyₙ₊₁ − n²yₙ = 0**
3. At x = 0: yₙ₊₂ = n²yₙ, which gives the Maclaurin series.
- y″ is already differentiated twice: n more times is yₙ₊₂.

## Go on
[Work one out](solve:Further: Leibnitz's Theorem)
[Series for equations](note:FP1 3.1)
