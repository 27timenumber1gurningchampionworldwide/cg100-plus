ref: edexcel FP1 6.1b
boards: edexcel
group: FP1: Differential Equations, Numerical
option: edexcel FP1
find: numerical solution of differential equations first order second order approximation (y_(n+1) - y_n)/h central difference step length Euler Simpson edexcel FP1 6.2
find: use the approximation to estimate the value of y at x = 0.2, step length h, second order differential equation numerical

# DE by Differences

Replace each derivative by differences of neighbouring y's, step h:
$$dy/dx≈(y_(n+1)-y_n)/h$$
$$dy/dx≈(y_(n+1)-y_(n-1))/(2h)$$
$$(d^2*y)/dx^2≈(y_(n+1)-2y_n+y_(n-1))/h^2$$
Then solve for yₙ₊₁ and step forward.

## First order
1. Euler: **yₙ₊₁ = yₙ + h × f(xₙ, yₙ)**
2. Two sides: **yₙ₊₁ = yₙ₋₁ + 2h × f(xₙ, yₙ)**. More exact, but needs two values to start: get y₁ from Euler.

## Second order
find: second order numerical, y0 and y1 given

y″ = x + y, y₀ = 1, y₁ = 1.1, h = 0.1:
1. y₂ = 2y₁ − y₀ + h²(x₁ + y₁)
2. = 2.2 − 1 + 0.01 × 1.2 = **1.212** at x = 0.2

## When dy/dx is given at the start
find: dy/dx = 1 at x = 0 find y1

y₀ = 1 and y′ = 1 at x = 0, same equation:
1. (y₁ − y₋₁)/(2h) = 1: y₁ − y₋₁ = 0.2
2. y₁ − 2y₀ + y₋₁ = h²(x₀ + y₀): y₁ + y₋₁ = 2.01
3. Add: 2y₁ = 2.21, **y₁ = 1.105**
+ Keep all the figures until the end. A table with n, xₙ, yₙ saves mistakes.
! xₙ and yₙ go into f, not xₙ₊₁.

## Go on
[Work one out](solve:Further: Euler's Method)
[Euler, improved Euler](note:J2)
[Simpson](note:J1)
