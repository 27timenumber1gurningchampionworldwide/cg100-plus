ref: aqa D2, edexcel 4.2
group: aqa D: Sequences and series, edexcel 4 Sequences and series
find: sequence sequences nth term recurrence relation term to term increasing decreasing periodic period order limit converges iteration u_n+1
find: find the first four terms, show that the sequence is periodic, find the limit L, state the period, deduce the sum of the first 100 terms

# Sequences

- **nth term** uₙ = ...: put n in.
- **Recurrence relation** uₙ₊₁ = f(uₙ): each term is made from the one before. You need u₁.

| Kind | Means |
|---|---|
| increasing | uₙ₊₁ > uₙ for every n |
| decreasing | uₙ₊₁ < uₙ for every n |
| periodic | the terms repeat: uₙ₊ₖ = uₙ, **period** (order) k |
| converges | gets closer and closer to a **limit** |

## Terms of a recurrence
find: work out u2 u3 u4, calculate terms, use the previous term

> uₙ₊₁ = 3uₙ − 4, u₁ = 3
u₂ = 3 × 3 − 4 = 5, u₃ = 11, u₄ = 29
On the calculator: 3, EXE, then 3 × Ans − 4, and EXE again and again.

## Periodic sequences
find: repeating sequence, sum of a periodic sequence, find u_100, order 2 order 3

**uₙ₊₁ = 6/uₙ, u₁ = 2:** 2, 3, 2, 3, ... period 2.
**u₁₀₀:** 100 is even, so u₁₀₀ = 3.
**Sum of 100 terms:** 50 pairs of (2 + 3) = **250**.
**uₙ = sin(nπ/2):** 1, 0, −1, 0, 1, ... period 4.
+ Show terms until the **first one comes back**, then say "so the sequence is periodic with period 2".

## The limit
find: sequence converges to L, find the limit as n tends to infinity, fixed point

At the limit the terms stop changing, so uₙ₊₁ = uₙ = L.
> uₙ₊₁ = 0.4uₙ + 9
1. L = 0.4L + 9
2. 0.6L = 9
3. **L = 15**

## Show it is increasing
find: prove that the sequence is increasing, show uₙ₊₁ - uₙ > 0

Work out uₙ₊₁ − uₙ and show it is **positive** for all n.
**uₙ = n/(n + 1):** the difference is (n + 1)/(n + 2) − n/(n + 1) = 1/((n + 1)(n + 2)). n is positive, so this is > 0: increasing.
! Three terms going up is not a proof.

## Go on
[Sequence: p and q, Limit, Sum](solve:Sequence: p and q, Limit, Sum Sₙ)
[Iteration](note:I2)
[Search: recursion](search:recursion)
