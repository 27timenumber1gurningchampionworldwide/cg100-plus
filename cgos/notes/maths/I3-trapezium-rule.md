ref: aqa I3, edexcel 9.4
group: aqa I: Numerical methods, edexcel 9 Numerical methods
find: trapezium rule numerical integration strips ordinates over estimate under estimate approximate area trapezoidal trapezoid
find: use the trapezium rule with 4 strips, explain whether your answer is an overestimate or an underestimate, how could the estimate be improved

# Trapezium Rule

**Area ≈ ½h(y₀ + yₙ + 2(y₁ + y₂ + ... + yₙ₋₁))** (given)
$$h=(b-a)/n$$ given
n **strips** need **n + 1** values of y (ordinates). First + last + 2 × the rest.

```fig 112
view 14 8 160 92 0 4.4 0 4.4
poly 0.5 0 1.5 0 1.5 1.05 0.5 0.65 fill:blue blue
poly 1.5 0 2.5 0 2.5 1.85 1.5 1.05 fill:blue blue
poly 2.5 0 3.5 0 3.5 3.05 2.5 1.85 fill:blue blue
plot 0.2*x^2+0.6 0.3 3.8 red thick
axes "" ""
view 190 8 336 92 0 4.4 0 4.4
poly 0.5 0 1.5 0 1.5 2.7 0.5 1.1 fill:blue blue
poly 1.5 0 2.5 0 2.5 3.5 1.5 2.7 fill:blue blue
poly 2.5 0 3.5 0 3.5 3.5 2.5 3.5 fill:blue blue
plot 3.6-0.4*(x-3)^2 0.2 3.8 red thick
axes "" ""
view
text 90 103 "convex: too big" c bold
text 264 103 "concave: too small" c bold
```

## Worked example
find: worked example, table of values, 4 strips, 5 ordinates

**∫ ln x dx from 1 to 3 with 4 strips**
1. h = (3 − 1)/4 = 0.5
2. The table:
| x | 1 | 1.5 | 2 | 2.5 | 3 |
|---|---|---|---|---|---|
| y | 0 | 0.4055 | 0.6931 | 0.9163 | 1.0986 |
3. ½ × 0.5 × (0 + 1.0986 + 2(0.4055 + 0.6931 + 0.9163))
4. = **1.28**
! 4 strips are 5 values. "5 ordinates" are 4 strips.
! Angles in **radians**.

## Too big or too small?
find: overestimate, underestimate, concave, convex, tops of the trapezia

- **Convex** (f'' > 0): the straight tops lie **above** the curve: **overestimate**.
- **Concave** (f'' < 0): they lie **below** it: **underestimate**. ln x is concave, so 1.28 is too small. (Exact: 3 ln 3 − 2 = 1.296.)
+ Give the reason: "the curve is concave, so the trapezia lie under it".

## Better, or between two bounds
find: improve the estimate, more strips, rectangles, upper and lower bound

- **More strips** (a smaller h) make it closer.
- **Rectangles** give two bounds: for a curve that goes up, the left heights make a sum that is too small, the right heights one that is too big. The area lies between.
Use it when f can't be integrated, or when there is only a table of values.

## Use it for a related integral
find: hence estimate, use your answer to estimate the integral of 3f(x)+2

From ∫f(x) dx ≈ 1.28 over 1 to 3: ∫(3f(x) + 2) dx ≈ 3 × 1.28 + 2 × 2 = 7.84.

## Go on
[Trapezium Rule](search:trapezium rule)
[Integral as a limit](note:H4)
[Percentage Error](solve:Percentage Error)
