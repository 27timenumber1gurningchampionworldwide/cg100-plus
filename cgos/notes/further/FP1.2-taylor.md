ref: edexcel FP1 2.1
boards: edexcel
group: FP1: Trigonometry, Calculus
option: edexcel FP1
find: Taylor series Taylor expansion about x = a powers of (x - a) approximation maclaurin edexcel FP1 2.2 2.4
find: find the Taylor series expansion in ascending powers of (x - pi/3) up to and including the term in, hence estimate

# Taylor Series

Like Maclaurin's, but about **x = a**: good near a.
$$f(x)=f(a)+f'(a)*(x-a)$$
$$+(f''(a))/(2!)*(x-a)^2+...$$ learn
The next term: f‴(a)(x − a)³/3!, and so on.
With x = a + h: f(a + h) = f(a) + h f′(a) + h² f″(a)/2! + …

## Method
1. Differentiate as often as needed.
2. Put x = **a** into each.
3. Divide by the factorials, write powers of **(x − a)**.
! Multiplying out the brackets. Leave (x − a)².

## Worked example
find: taylor series of square root x

√x about x = 4, up to (x − 4)³:
| n | nth derivative | at 4 | ÷ n! |
|---|---|---|---|
| 0 | x^½ | 2 | 2 |
| 1 | ½x^(−½) | ¼ | ¼ |
| 2 | −¼x^(−3/2) | −1/32 | −1/64 |
| 3 | ⅜x^(−5/2) | 3/256 | 1/512 |

√x = 2 + (x − 4)/4 − (x − 4)²/64 + (x − 4)³/512 − …
√4.1 ≈ 2 + 0.025 − 0.000156 + 0.000002 = **2.024846**

## Which a?
Take the a where you know the exact values, close to the x you want: for sin 31° use a = π/6 and h = π/180.
! Degrees. Radians always.

## Go on
[Work one out](solve:Further: Taylor Series)
[Maclaurin](note:D5)
[Limits](note:D7)
[Equations by series](note:FP1 3.1)
