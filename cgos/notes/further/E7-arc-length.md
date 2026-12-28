ref: aqa E7, edexcel FP2 2.2, ocr 8.06b, mei TC8
boards: aqa edexcel ocr mei
option: edexcel FP2, ocr Additional Pure, mei Pure with Technology
group: Further Calculus
find: arc length length of a curve surface area of revolution curved surface area rotated parametric
find: find the length of the arc of the curve between, find the area of the surface generated when the arc is rotated about the x-axis

# Arc Length, Surface Area

@ aqa edexcel ocr
$$s=∫sqrt(1+(dy/dx)^2)*dx$$ given
$$s=∫sqrt(dot(x)^2+dot(y)^2)*dt$$ given
The same root goes into the surface area about the x-axis:
$$S=∫2π*y*sqrt(1+(dy/dx)^2)*dx$$ given
@ mei
$$s=∫sqrt(1+(dy/dx)^2)*dx$$
$$s=∫sqrt(dot(x)^2+dot(y)^2)*dt$$
Not in the booklet: the question gives the formula. MEI asks for arc length only, not for surface area.
@ all

## Why
find: derive the arc length

A small piece of curve is the hypotenuse of δx and δy: (δs)² = (δx)² + (δy)². It sweeps out a band of length 2πy and width δs.

## Method
1. Differentiate.
2. Work out 1 + (dy/dx)² (or $dot(x)^2+dot(y)^2$) and make it a **perfect square**. It nearly always is one.
3. Take the root, integrate.
+ Show the perfect square: that line carries marks.
- √(1 + f²) is not 1 + f.

## Worked example: Cartesian
find: arc length of y = cosh x catenary

y = cosh x from 0 to ln 2
1. 1 + sinh²x = cosh²x
2. s = ∫cosh x dx = sinh(ln 2) = ½(2 − ½) = **¾**
3. S = 2π∫cosh²x dx = π[x + ½ sinh 2x] = **π(ln 2 + 15/16)**

## Worked example: parametric
x = 3t², y = 3t − t³, t from 0 to 1
1. $dot(x)^2+dot(y)^2$ = 36t² + 9(1 − t²)² = 9(1 + t²)²
2. s = ∫3(1 + t²) dt = [3t + t³] = **4**
@ edexcel mei
## Polar curves
find: arc length in polar coordinates

@ edexcel
$$s=∫sqrt(r^2+(dr/dθ)^2)*dθ$$ given
@ mei
$$s=∫sqrt(r^2+(dr/dθ)^2)*dθ$$
@ edexcel mei
r = 1 + cos θ all the way round: r² + r′² = 2 + 2 cos θ = 4 cos²(θ/2), so s = 2∫2 cos(θ/2) dθ from 0 to π = **8**
@ all

## Go on
[Work one out](solve:Further: Arc Length, Surface)
@ aqa edexcel
[Hyperbolic identities](note:H6)
@ all
