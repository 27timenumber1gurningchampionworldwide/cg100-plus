ref: aqa D1, edexcel 4.1, ocr 4.05a, mei Pa1
group: Further Algebra and Functions
find: roots of polynomials sum of the roots product alpha beta gamma delta coefficients cubic quartic symmetric functions Vieta poly-roots
find: find the value of alpha^2 + beta^2 + gamma^2, given that the roots of the cubic equation are

# Roots and Coefficients

For ax³ + bx² + cx + d = 0 with roots α, β, γ:
| | |
|---|---|
| Σα = α + β + γ | −b/a |
| Σαβ = αβ + βγ + γα | c/a |
| αβγ | −d/a |

The signs go **−, +, −, +**. Learn them.

## Quadratic and quartic
find: sum of the roots of a quartic

| | ax² + bx + c | ax⁴ + bx³ + cx² + dx + e |
|---|---|---|
| Σα | −b/a | −b/a |
| Σαβ | c/a (the product) | c/a (six pairs) |
| Σαβγ | | −d/a (four threes) |
| αβγδ | | e/a |

! Forgetting to divide by a.
! A missing term: x³ + 2x − 5 = 0 has Σα = 0.

## Useful sums
find: sum of the squares of the roots, sum of cubes, sum of reciprocals

Write what you want with Σα, Σαβ and the product:
$$sum(α^2)=(sum(α))^2-2*sum(αβ)$$
| Cubic: want | It is |
|---|---|
| α² + β² + γ² | (Σα)² − 2Σαβ |
| 1/α + 1/β + 1/γ | Σαβ ÷ αβγ |
| α²β² + β²γ² + γ²α² | (Σαβ)² − 2αβγ Σα |
| α³ + β³ + γ³ | (Σα)³ − 3ΣαΣαβ + 3αβγ |
| (1 + α)(1 + β)(1 + γ) | 1 + Σα + Σαβ + αβγ |

+ Σα² < 0 proves that some roots are **not real**.

## Worked example
find: 2x^3 - 4x^2 + 3x + 5 = 0

2x³ − 4x² + 3x + 5 = 0
1. Σα = 2, Σαβ = 3/2, αβγ = −5/2
2. Σα² = 2² − 2 × 3/2 = 1
3. Σ1/α = (3/2) ÷ (−5/2) = −3/5
4. For cubes use the equation itself: each root has 2α³ = 4α² − 3α − 5. Add the three: 2Σα³ = 4(1) − 3(2) − 15 = −17, so Σα³ = −17/2
+ The 5 is counted three times, once for each root.

## Go on
[Work one out](solve:Further: Roots of Polynomials)
[Equation with new roots](note:D2)
[Complex roots in pairs](note:B1)
