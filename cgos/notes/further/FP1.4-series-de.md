ref: edexcel FP1 3.1
boards: edexcel
group: FP1: Differential Equations, Numerical
option: edexcel FP1
find: series solution of a differential equation Taylor series method repeated differentiation powers of x initial conditions
find: find a series solution for y in ascending powers of x up to and including the term in x^4

# Series for a DE

For equations you can't solve: find y, y′, y″, … at the start point from the equation itself, then write the Taylor series.

## Method
1. Put the start values in: get y″ (or y′).
2. **Differentiate the equation.** Products: product rule. y² gives 2yy′.
3. Put the values in again: the next derivative. Go on.
4. y = y(0) + y′(0)x + y″(0)x²/2! + y‴(0)x³/3! + …

## Worked example
y″ + 2xy′ − y = 0, y = 1 and y′ = 1 at x = 0, up to x⁴
1. x = 0: y″ = y − 2xy′ = **1**
2. Differentiate: y‴ + 2xy″ + 2y′ − y′ = 0, so y‴ = −y′ = **−1**
3. Again: y⁽⁴⁾ + 2xy‴ + 2y″ + y″ = 0, so y⁽⁴⁾ = −3y″ = **−3**
4. y = 1 + x + x²/2 − x³/6 − 3x⁴/24
**y = 1 + x + ½x² − ⅙x³ − ⅛x⁴ + …**
+ Write each differentiated equation down before you put 0 in: it has its own mark.
! Putting x = 0 in first and then differentiating.
! Forgetting the factorials.
Start at x = a, not 0: powers of (x − a).

## Go on
[Work one out](solve:Further: Series Solution of a DE)
[Taylor series](note:FP1 2.1)
