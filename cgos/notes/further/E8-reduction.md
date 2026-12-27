ref: aqa E8, edexcel FP2 2.1, ocr 8.06a
boards: aqa edexcel ocr
option: edexcel FP2, ocr Additional Pure
group: Further Calculus
find: reduction formula reduction formulae I_n in terms of I_(n-1) I_(n-2) integration by parts recurrence
find: show that I_n = , hence find the exact value of I_4

# Reduction Formulae

A rule that gives $I_n$ from $I_(n-1)$ or $I_(n-2)$. **Find it by parts**, then step down to an integral you can do.

## Method
1. Split: one part to differentiate that brings n down, one to integrate.
2. Integrate by parts. Put in the limits.
3. Write what is left with Iₙ₋₁ or Iₙ₋₂ (and Iₙ).
4. Collect Iₙ on one side.

## A power times e
find: x^n e^x

$$I_n=∫_0^1 x^n*e^x*dx$$
1. u = xⁿ, v′ = eˣ: [xⁿeˣ] − n∫xⁿ⁻¹eˣ dx
2. **Iₙ = e − nIₙ₋₁**
3. I₀ = e − 1, I₁ = 1, I₂ = e − 2, I₃ = e − 3(e − 2) = **6 − 2e**

## A power of sin or cos
find: sin^n x cos^n x reduction formula 0 to pi/2

$$I_n=∫_0^(π/2) sin^n(x)*dx$$
1. Split sinⁿx = sinⁿ⁻¹x × sin x
2. Parts: [−sinⁿ⁻¹x cos x] + (n − 1)∫sinⁿ⁻²x cos²x dx. The bracket is 0 for n ≥ 2.
3. cos²x = 1 − sin²x: Iₙ = (n − 1)(Iₙ₋₂ − Iₙ)
4. **nIₙ = (n − 1)Iₙ₋₂**
5. I₄ = ¾ × ½ × I₀ = ¾ × ½ × π/2 = **3π/16**
+ Say which n it holds for (here n ≥ 2).

## Which split?
| Integral | First step |
|---|---|
| xⁿ × eˣ, sin x, cos x | u = xⁿ |
| (ln x)ⁿ | u = (ln x)ⁿ, v′ = 1 |
| sinⁿx, cosⁿx | take one factor off |
| tanⁿx | tan²x = sec²x − 1, no parts |
| (1 − x²)ⁿ, xⁿ√(1 − x) | parts, then write x² or x with the bracket |

! Stopping before the lowest one: work out I₀ or I₁ itself.

## Go on
[Work one out](solve:Further: Reduction Formula Iₙ)
[Improper integrals](note:E1)
