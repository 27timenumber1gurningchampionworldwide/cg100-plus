ref: aqa G5, edexcel 7.5
group: aqa G: Differentiation, edexcel 7 Differentiation
find: implicit differentiation parametric differentiation dy/dx in terms of t curve given by x^2 + xy + y^2 gradient of circle
find: find dy/dx in terms of x and y, find the coordinates where the tangent is parallel to the x-axis, equation of normal at the point where t = 2

# Implicit and Parametric

**Implicit** (x and y mixed): differentiate each term by x. A term with y gets **× dy/dx**.
| Term | Becomes |
|---|---|
| y² | 2y dy/dx |
| xy | x dy/dx + y (product rule) |
| sin y | cos y dy/dx |
**Parametric:**
$$dy/dx=(dy/dt)/(dx/dt)$$ learn

## Implicit: worked example
find: x^2 + xy + y^2 = 12, collect the dy/dx terms, factorise

**x² + xy + y² = 12**
1. 2x + (x dy/dx + y) + 2y dy/dx = 0
2. (x + 2y) dy/dx = −2x − y
3. **dy/dx = −(2x + y)/(x + 2y)**
At (2, 2): −6/6 = −1, so the tangent is y = −x + 4.
! The number on the right side becomes **0**.

## Stationary and vertical
find: tangent parallel to the x-axis, parallel to the y-axis, maximum value of y

- **Tangent parallel to the x-axis:** the top is 0. y = −2x, put into the curve: x² − 2x² + 4x² = 12, x = ±2: **(2, −4) and (−2, 4)**.
- **Parallel to the y-axis:** the bottom is 0: x + 2y = 0.
! 2x + y = 0 alone is not the answer. It needs the curve's equation too.

## Parametric: worked example
find: x = t^2, y = 2t, tangent at t = 2, cartesian equation of the tangent

**x = t², y = 2t. The tangent at t = 2.**
1. dx/dt = 2t, dy/dt = 2
2. dy/dx = 2/(2t) = 1/t = 1/2
3. The point: (4, 4)
4. y − 4 = ½(x − 4), so **y = ½x + 2**
**Meets the curve again?** Put x and y in t into the line and solve for t.
**Stationary:** dy/dt = 0 (and dx/dt not 0). **Vertical:** dx/dt = 0.
! dy/dx is not dx/dt ÷ dy/dt. y is on top.

## Go on
[Implicit Curve](solve:Implicit Curve)
[Parametric Curve](solve:Parametric Curve)
[Parametric equations](note:C3)
