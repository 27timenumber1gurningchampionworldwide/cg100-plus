ref: aqa E1, edexcel 5.2, ocr 4.08c, mei Pc1
group: Further Calculus
find: improper integral infinite limit infinity undefined converge diverge limiting process integrand not defined unbounded
find: aqa E9 explain why the integral is improper, evaluate the improper integral showing the limiting process used

# Improper Integrals

An integral is improper if a limit is **±∞**, or the function is **undefined** somewhere from one limit to the other. Put a letter in that place, integrate, then let the letter tend to it.

## Infinite limit
find: integral from 0 to infinity, exponential

∫xe⁻²ˣ dx from 0 to ∞
1. The limit of $∫_0^t x*e^(-2x)*dx$ as t → ∞
2. By parts: [−½xe⁻²ˣ − ¼e⁻²ˣ] from 0 to t
3. = −½te⁻²ᵗ − ¼e⁻²ᵗ + ¼
4. As t → ∞, te⁻²ᵗ → 0 and e⁻²ᵗ → 0
5. = **¼**
+ Write the limit line. It has its own mark, even when the answer is easy.
+ Quote: xᵏe⁻ˣ → 0 as x → ∞.

@ aqa
## Prove the limit
find: prove that x^k e^-x tends to 0, show that the limit is 0

Show that xᵏe⁻ˣ → 0 as x → ∞, for k > 0. Take a whole number n > k.
1. For x > 0 every term of the series of eˣ is positive, so eˣ > xⁿ/n!
2. 0 < xᵏe⁻ˣ < xᵏ × n!/xⁿ = n!/xⁿ⁻ᵏ
3. n − k > 0, so the right side → 0. What lies between has to go to 0 too.
@ all

## Undefined at an end
find: ln x between 0 and 1, 1/sqrt(x)

∫ln x dx from 0 to 1: improper as ln x is **not defined at x = 0**.
1. From a to 1: [x ln x − x] = −1 − a ln a + a
2. As a → 0⁺, a ln a → 0 and a → 0
3. = **−1**
+ Quote: xᵏ ln x → 0 as x → 0⁺ (k > 0).

## Undefined in between
find: split the integral, integrand undefined in the middle

∫1/x² from −1 to 1 is undefined at 0. **Split it** at 0 and take two limits. Here both grow without limit, so the integral has no value.
! Putting −1 and 1 straight in. That gives −2, which can't be right: 1/x² is never negative.

## Does it converge?
| Integral | Has a value when |
|---|---|
| 1/xᵖ from 1 to ∞ | p > 1 |
| 1/xᵖ from 0 to 1 | p < 1 |
| e⁻ᵏˣ from 0 to ∞ | k > 0 |

## Explain why it is improper
+ "The upper limit is infinite" or "ln x is not defined at x = 0". Name the **place**.

## Go on
[Work one out](solve:Further: Integral, Mean, Volume)
@ aqa edexcel
[Limits](note:D7)
@ all
