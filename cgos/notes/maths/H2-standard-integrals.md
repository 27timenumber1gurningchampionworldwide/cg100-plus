ref: aqa H2, edexcel 8.2
group: aqa H: Integration, edexcel 8 Integration
find: integrals table integrate x^n 1/x e^kx sin kx cos kx sec squared ln sin squared cos squared tan squared trig identities before integrating
find: find the integral, integrate root x, integrate (2x+1)^5, integrate sin^2 x, integrate 1/(2x+3)

# Standard Integrals

| f(x) | ∫f(x) dx (+ c) | |
|---|---|---|
| xⁿ (n not −1) | xⁿ⁺¹/(n + 1) | learn |
| 1/x | ln\|x\| | learn |
| eᵏˣ | eᵏˣ/k | learn |
| sin kx | −cos kx/k | learn |
| cos kx | sin kx/k | learn |
| tan x | ln\|sec x\| | given |
| cot x | ln\|sin x\| | given |
@ edexcel
The booklet also has sec² kx, sec kx, cosec kx, and tan and cot with kx.
@ all
! Dividing by k, not times k. And **−cos** for sin.

## Powers of x
find: rewrite roots and fractions, expand brackets first, split the fraction

**Write every term as axⁿ. Add 1 to the power, divide by the new power.**
| f(x) | Write | Integral |
|---|---|---|
| 6x² | | 2x³ |
| √x | x^(1/2) | (2/3)x^(3/2) |
| 4/x² | 4x⁻² | −4/x |
| (x + 1)/x | 1 + 1/x | x + ln\|x\| |
| 5 | | 5x |

## A bracket ax + b inside
find: linear inside, integrate (ax+b)^n, integrate 1/(ax+b), reverse chain rule

**Integrate the outside, then divide by a.**
| f(x) | Integral |
|---|---|
| (2x + 1)⁵ | (2x + 1)⁶/12 |
| 1/(3x + 2) | (1/3) ln\|3x + 2\| |
| e^(5x − 1) | e^(5x − 1)/5 |
| 1/(2x + 1)² | −1/(2(2x + 1)) |
! Only when the inside is a straight line ax + b. Not for x² + 1.

## f'(x)/f(x) and friends
find: top is the derivative of the bottom, ln of the bottom, integrate by recognition, x/(x^2+1)

**∫ f'(x)/f(x) dx = ln|f(x)| + c**
@ aqa
This one is in the booklet.
@ edexcel
This one is **not** in the booklet: learn it.
@ all

**∫ x/(x² + 1) dx** = ½ ln(x² + 1). The top is half of the derivative of the bottom.
**∫ x(x² + 1)³ dx** = (x² + 1)⁴/8. Guess the bracket to the next power, differentiate it, mend the number in front.
**∫ sin⁴x cos x dx** = sin⁵x/5.

## Trig squares and products
find: integrate sin squared x, cos squared, tan squared, sin x cos x, sin 3x cos 2x, use a double angle formula, sec squared

| Integral of | First write | Answer |
|---|---|---|
| sin²x | ½(1 − cos 2x) | x/2 − (sin 2x)/4 |
| cos²x | ½(1 + cos 2x) | x/2 + (sin 2x)/4 |
| tan²x | sec²x − 1 | tan x − x |
| sin x cos x | ½ sin 2x | −(cos 2x)/4 |
sec² kx integrates to (tan kx)/k. For sin³x write sin x(1 − cos²x): −cos x + (cos³x)/3.
! sin²x does **not** integrate to sin³x/3.

## Go on
[Substitution and by parts](note:H5)
[Partial fractions](note:H6)
[Search: integral](search:integral)
