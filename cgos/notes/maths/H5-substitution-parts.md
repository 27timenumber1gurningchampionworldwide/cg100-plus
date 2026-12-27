ref: aqa H5, edexcel 8.5
group: aqa H: Integration, edexcel 8 Integration
find: integration by substitution integration by parts reverse chain rule change the limits u = dx = du integrate ln x integrate x cos x integrate x e^x choose u
find: use the substitution u = , using integration by parts, find the exact value of the integral, integrate twice by parts

# Substitution and By Parts

$$∫u*dv/dx*dx=u*v-∫v*du/dx*dx$$ given
| It looks like | Use |
|---|---|
| f'(x) stands beside f(x) | reverse chain rule |
| "use u = ..." or a root inside | **substitution** |
| x × eˣ, x × sin x, ln x | **parts** |
| a fraction with factors below | partial fractions |
| sin², cos², tan² | an identity first |

## Substitution
find: worked example, u = root x, replace dx, change limits

**∫ 1/(1 + √x) dx from 0 to 4 with u = √x**
1. x = u², so dx/du = 2u: **dx = 2u du**
2. **Limits:** x = 0 is u = 0, x = 4 is u = 2
3. ∫ 2u/(1 + u) du = ∫ (2 − 2/(1 + u)) du
4. = [2u − 2 ln|1 + u|] from 0 to 2
5. = **4 − 2 ln 3**
+ Change **all three**: the x's, the dx and the limits.
! Without limits, go back to x at the end.
No u given? Take what is under the root, in the bracket or in the power.

## By parts
find: integrate x e^(2x), which is u, LATE, choose dv/dx

**∫ x e²ˣ dx**
1. u = x, dv/dx = e²ˣ
2. du/dx = 1, v = ½e²ˣ
3. = ½x e²ˣ − ∫ ½e²ˣ dx
4. = **½x e²ˣ − ¼e²ˣ + c**
**Choose u:** the first of ln x, then xⁿ, then the rest. x gets simpler when differentiated, ln x can't be integrated at once.
**With limits:** put them into uv as well.

## Integrate ln x
find: integral of ln x, x ln x - x

∫ 1 × ln x dx: u = ln x, dv/dx = 1. So x ln x − ∫ x × (1/x) dx = **x ln x − x + c**.

## By parts twice
find: integrate x^2 e^x, x^2 sin x

**∫ x²eˣ dx** = x²eˣ − ∫ 2x eˣ dx = x²eˣ − 2(x eˣ − eˣ) = **eˣ(x² − 2x + 2) + c**
! Keep the second one in a bracket: the minus belongs to all of it.

## Go on
[Integration by Substitution](solve:Integration by Substitution)
[Integration by Parts](solve:Integration by Parts)
[Standard integrals](note:H2)
