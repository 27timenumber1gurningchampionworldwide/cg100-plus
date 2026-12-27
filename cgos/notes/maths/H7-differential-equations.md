ref: aqa H7, edexcel 8.7
group: aqa H: Integration, edexcel 8 Integration
find: differential equation separate the variables separable separation of variables general solution particular solution initial condition boundary dy/dx = xy
find: solve the differential equation, given that y = 2 when x = 0, find y in terms of x, giving your answer in the form y = f(x)

# Solve a Differential Equation

1. **Separate:** all y with dy on the left, all x with dx on the right.
2. Integrate both sides, **+ c on one side**.
3. Put in the known pair to find c.
4. Make y the subject, if asked.

## Worked example
find: dy/dx = xy, exponential of both sides, A = e^c

**dy/dx = xy, y = 2 when x = 0 (y > 0)**
1. ∫ (1/y) dy = ∫ x dx
2. ln y = x²/2 + c
3. ln 2 = 0 + c, so c = ln 2
4. y = e^(x²/2 + ln 2) = **2e^(x²/2)**
+ Line 1 with **both** integral signs and dy, dx is a mark.
! e^(x²/2 + c) is **A**e^(x²/2), not e^(x²/2) + c.
! Put c in as soon as you integrate, not at the end.

## With a k in it
find: cooling, dT/dt = -k(T - 20), find k from a second condition, newton's law of cooling

**dT/dt = −k(T − 20), T = 90 at t = 0**
1. ∫ 1/(T − 20) dT = ∫ −k dt
2. ln(T − 20) = −kt + c, and c = ln 70
3. **T = 20 + 70e⁻ᵏᵗ**
A second pair of values gives k.

## Two factors with y
find: logistic, dP/dt = P(10-P), partial fractions in a differential equation

dP/dt = P(10 − P): the left side is ∫ 1/(P(10 − P)) dP. Use **partial fractions**: (1/10)(1/P + 1/(10 − P)).

## Separate it?
| Equation | Left | Right |
|---|---|---|
| dy/dx = x/y | y dy | x dx |
| dy/dx = e^(x − y) | eʸ dy | eˣ dx |
| dy/dx = xy + x | dy/(y + 1) | x dx |
| dy/dx = y² | dy/y² | dx |
! y and x must be **multiplied**. Factorise first when there is a sum.
@ edexcel
## Family of solution curves
find: sketch members of the family, general solution curves, family of curves

Each value of c gives one curve. The general solution is all of them, a **family**.
```fig 110
view 14 6 190 104 -3 3 -3 5
axes "x" "y"
plot x^2-2 -2.6 2.6 blue
plot x^2-1 -2.4 2.4 blue
plot x^2 -2.2 2.2 blue thick
plot x^2+1 -2 2 blue
plot x^2+2 -1.7 1.7 blue
view
text 200 24 "dy/dx = 2x" bold
text 200 46 "y = x² + c" blue bold
text 200 70 "c = −2, −1, 0, 1, 2"
```
A condition picks the one curve that goes through that point.
@ all
## Go on
[Differential Equation](solve:Differential Equation)
[Making a differential equation](note:G6)
[What the solution means](note:H8)
