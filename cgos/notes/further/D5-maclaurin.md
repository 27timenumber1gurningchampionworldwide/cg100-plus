ref: aqa D5, edexcel 4.5, ocr 4.08a, mei Ps3
group: Further Algebra and Functions
find: mei Ps4 Ps5
find: ocr 4.08b
find: maclaurin series expansion power series general term standard series range of validity McLaurin mclaurin macluarin approximation
find: aqa D6, edexcel 4.6, find the first three non-zero terms in the series expansion of, in ascending powers of x

# Maclaurin Series

$$f(x)=f(0)+x*f'(0)+x^2/2!*f''(0)+...$$ given
The next is x³/3! × f‴(0). The general term is xʳ/r! × f⁽ʳ⁾(0). For a mixture of known functions, use the **known series** instead.

## The known series
find: series for e^x ln(1+x) sin x cos x (1+x)^n, values of x for which it is valid

All are given. You must know when they are **valid**.
| f(x) | Series | Valid |
|---|---|---|
| eˣ | 1 + x + x²/2! + … + xʳ/r! | all x |
| sin x | x − x³/3! + x⁵/5! − … | all x (radians) |
| cos x | 1 − x²/2! + x⁴/4! − … | all x (radians) |
| ln(1 + x) | x − x²/2 + x³/3 − … | −1 < x ≤ 1 |
| (1 + x)ⁿ | 1 + nx + n(n − 1)x²/2! + … | −1 < x < 1; all x if n is 1, 2, 3 … |

@ edexcel
arctan x = x − x³/3 + x⁵/5 − … is given too, valid for −1 ≤ x ≤ 1.
@ all
For ln(1 + 3x) put 3x for x everywhere: valid for −1 < 3x ≤ 1, so −⅓ < x ≤ ⅓.
General term of ln(1 + 3x): (−1)ʳ⁺¹ 3ʳxʳ/r.

## See it
More terms fit sin x further out:
```fig 130
slider N 2 1 4 1 "Number of terms"
view 10 6 350 126 -7 7 -2.5 2.5
axes
plot sin(x) -7 7 grey thick
plot x-int((N+2)/4)*x^3/6+int((N+1)/4)*x^5/120-int(N/4)*x^7/5040 -7 7 red
```

## By differentiating
find: find f'(0) f''(0), show that the series is

f(x) = ln(1 + sin x):
1. f(0) = 0
2. f′(x) = cos x/(1 + sin x), f′(0) = 1
3. f″(x) = −1/(1 + sin x), f″(0) = −1
4. f‴(x) = cos x/(1 + sin x)², f‴(0) = 1
5. f(x) = x − x²/2 + x³/6 + …
! Leaving out the factorial: the x³ term is f‴(0)**/3!**.

## By combining
find: product of two series, compound function

e^(2x) cos x up to x³:
1. e^(2x) = 1 + 2x + 2x² + (4/3)x³
2. cos x = 1 − x²/2
3. Multiply, keep powers up to x³: 1 + 2x + (3/2)x² + (1/3)x³
+ Write (2x)² with its bracket: 4x², not 2x².

## Go on
[Work one out](solve:Further: Maclaurin Series)
@ aqa edexcel
[Limits](note:D7)
@ all
[Two-term binomial](search:binomial expansion)
