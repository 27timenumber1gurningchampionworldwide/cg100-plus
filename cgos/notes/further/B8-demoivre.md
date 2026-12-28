ref: aqa B8, edexcel 2.8, ocr 4.02q, mei Pj13
group: Complex Numbers
find: mei Pj12
find: de moivre's theorem demoivre powers of complex numbers multiple angle formula cos 4 theta sin 5 theta tan 3 theta in terms of powers express
find: express cos^4 theta in terms of multiple angles, show that sin 5 theta =, integrate sin^5, hence solve

# De Moivre's Theorem

To raise to a power, raise the **modulus** to the power and **multiply** the argument.
$$(r(cosθ+isinθ))^n$$ given
= rⁿ(cos nθ + i sin nθ), for every integer n.

## Prove it
find: prove de Moivre's theorem by induction

For n = 1, 2, 3, … with modulus 1:
1. n = 1: both sides are cos θ + i sin θ. True.
2. Assume (cos θ + i sin θ)ᵏ = cos kθ + i sin kθ.
3. Multiply by cos θ + i sin θ. Real part: cos kθ cos θ − sin kθ sin θ = cos (k + 1)θ
4. Imaginary part: sin kθ cos θ + cos kθ sin θ = sin (k + 1)θ. Conclude.

## A power
find: find (1+i)^10, evaluate power of complex number

Find (1 + √3 i)⁵.
1. Modulus 2, argument π/3
2. 2⁵(cos 5π/3 + i sin 5π/3)
3. = 32(1/2 − (√3/2)i) = 16 − 16√3 i

## cos nθ or sin nθ in powers
find: multiple angle formula, show that cos 4 theta = 8cos^4 theta - 8 cos^2 theta + 1

Expand (c + is)ⁿ with the binomial, then take the **real** part for cos, the **imaginary** part for sin. (c = cos θ, s = sin θ)
1. (c + is)⁴ = c⁴ + 4c³(is) + 6c²(is)² + 4c(is)³ + (is)⁴
2. Powers of i: i² = −1, i³ = −i, i⁴ = 1
3. Real: cos 4θ = c⁴ − 6c²s² + s⁴
4. Use s² = 1 − c²: cos 4θ = 8c⁴ − 8c² + 1
5. Imaginary: sin 4θ = 4c³s − 4cs³
+ Write "comparing real parts". It is a mark.

## tan nθ
find: tan 3 theta in terms of tan theta, divide by cos cubed

Find sin nθ and cos nθ, divide, then divide top and bottom by cⁿ. With t = tan θ:
$$tan(3θ)=(3t-t^3)/(1-3t^2)$$
The equation tan 3θ = 1 then solves the cubic t³ − 3t² − 3t + 1 = 0: t = tan π/12, tan 5π/12, tan 9π/12.

## Powers in multiple angles
find: express sin^3 theta in terms of sin 3 theta, express cos^4 theta in the form a cos 4 theta + b cos 2 theta + c, integrate powers of cos

With z = cos θ + i sin θ:

| | equals |
|---|---|
| z + 1/z | 2 cos θ |
| z − 1/z | 2i sin θ |
| zⁿ + 1/zⁿ | 2 cos nθ |
| zⁿ − 1/zⁿ | 2i sin nθ |

Write cos⁴ θ in multiple angles.
1. (2 cos θ)⁴ = (z + 1/z)⁴
2. = z⁴ + 4z² + 6 + 4/z² + 1/z⁴
3. Pair them: = 2 cos 4θ + 4(2 cos 2θ) + 6
4. cos⁴ θ = (cos 4θ + 4 cos 2θ + 3)/8
+ This is how to integrate cos⁴ θ or sin⁵ θ.
! Forgetting i in 2i sin θ. (2i sin θ)³ = −8i sin³ θ.

## Go on
[Work one out: cos nθ, sin nθ](solve:Further: de Moivre, sin 5θ)
[Sums of series, C + iS](note:B8b)
[nth roots](note:B10)
