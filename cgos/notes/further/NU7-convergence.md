ref: mei NU7
boards: mei
group: Numerical Methods
option: mei Numerical Methods
find: order of convergence first order second order ratio of differences extrapolation to infinity order of a method error analysis mei NU8 improved approximation spreadsheet
find: what do the ratios tell you about the order, use extrapolation to find an improved estimate, justify the precision quoted

# Order, Extrapolation

Ratio of differences: r = (new difference) ÷ (the difference before).
| Halving h, r near | Order of the method | Rules |
|---|---|---|
| ½ | first | forward difference |
| ¼ | second | trapezium, midpoint, central difference |
| 1/16 | fourth | Simpson |

> Extrapolate to infinity: last value + last difference × r/(1 − r)

## Worked example
find: extrapolation to infinity trapezium rule

Trapezium rule, e^(−x²) from 0 to 1:
| n | Tₙ | Difference | Ratio |
|---|---|---|---|
| 1 | 0.683 940 | | |
| 2 | 0.731 370 | 0.047 430 | |
| 4 | 0.742 984 | 0.011 614 | 0.2449 |
| 8 | 0.745 866 | 0.002 882 | 0.2481 |

1. The ratios approach **0.25**: second order.
2. r/(1 − r) = 0.25/0.75 = ⅓
3. 0.745 866 + ⅓ × 0.002 882 = **0.746 827**
4. The same from the row before: 0.742 984 + ⅓ × 0.011 614 = 0.746 855. They agree to 4 places: **0.7468** or 0.747 is safe.
+ Say why you trust the figures: two estimates agree to that many places.
+ Ratios settling elsewhere, such as 0.354: use **that** r. The order is then not the usual one.

## Iterations
find: order of convergence of an iteration first order second order

Errors: εₙ₊₁ ≈ constant × εₙᵏ: order **k**. From a table of differences d:
| dₙ₊₁/dₙ | dₙ₊₁/dₙ² | |
|---|---|---|
| nearly constant (not 0) | grows | **first** order |
| goes to 0 | nearly constant | **second** order |
| goes to 0 | grows | between the two: secant |

- Fixed point: first order, r ≈ g′(root). Extrapolate the same way.
- Newton-Raphson: second order: right places about double each step. A repeated root: only first.
- Bisection: r = ½.

## Usual mistakes
! The order of a **method** (error with h) and the order of convergence of its **sequence** (error to error) are not the same thing. Halving h with the trapezium rule gives a first order sequence with r = ¼.
! All the digits of the spreadsheet as the answer. Quote only the certain ones.

## Go on
[Work one out](solve:Further: Ratio of Differences)
[Integration rules](note:Nc3)
[Solving equations](note:Ne1)
