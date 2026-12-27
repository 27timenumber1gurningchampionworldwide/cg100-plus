ref: aqa D5, edexcel 4.5
group: aqa D: Sequences and series, edexcel 4 Sequences and series
find: geometric sequence geometric series geometric progression GP common ratio nth term sum of n terms sum to infinity convergent converges divergent modulus of r
find: show that the common ratio is, find the sum to infinity, explain why the sum to infinity exists, first term to exceed

# Geometric Sequences

**Multiply by the same number, r, each time.**
$$u_n=a*r^(n-1)$$ learn
$$S_n=(a(1-r^n))/(1-r)$$ given
Sum to infinity, only when |r| < 1:
$$S_∞=a/(1-r)$$ given
u, S :: the nth term uₙ and the sum of n terms Sₙ
a :: the first term
r :: the common ratio, any term ÷ the one before

## Does it converge?
find: explain why the series is convergent, condition for sum to infinity, |r|<1, range of x for which the series converges

```fig 112
view 25 8 175 100 0 8 0 10
axes "n" "S"
line 0 8 8 8 grey dash
dot 1 4
dot 2 6
dot 3 7
dot 4 7.5
dot 5 7.75
dot 6 7.875
dot 7 7.94
view
text 74 84 "a = 4, r = 1/2" l
text 178 22 "limit 8" l
view 235 8 350 100 0 8 0 34
axes "n" "S"
dot 1 1 3
dot 2 3 3
dot 3 7 3
dot 4 15 3
dot 5 31 3
view
text 262 30 "r = 2" l
text 250 48 "no limit" l
```
"Convergent" or "S∞ exists" means **−1 < r < 1**, which is |r| < 1. Say this and show your r fits.
**1 + 3x + 9x² + ...** has r = 3x, so it converges for |3x| < 1: **−1/3 < x < 1/3**.

## Find a and r
find: divide the equations, 2nd term is 12 and 5th term is, two values of r

**The 2nd term is 12 and the 5th is 40.5.**
1. ar = 12 and ar⁴ = 40.5
2. Divide: r³ = 3.375, so **r = 1.5**
3. a = 12/1.5 = **8**
! An even power, such as r² = 9, gives **r = 3 or r = −3**.
**From S∞:** 2nd term 6 and S∞ = 25: a = 25(1 − r), so 25r(1 − r) = 6, 25r² − 25r + 6 = 0, r = 2/5 or 3/5. Both have |r| < 1, so both count.

## How many terms?
find: least value of n, logs, first term greater than, sum exceeds, use logarithms

**8, 12, 18, ...: the first term over 1000**
1. 8 × 1.5ⁿ⁻¹ > 1000
2. 1.5ⁿ⁻¹ > 125
3. n − 1 > ln 125/ln 1.5 = 11.9...
4. n > 12.9, so **n = 13**
! Dividing by the log of a number **smaller than 1** (such as ln 0.8) turns the sign round: that log is negative.

## Terms with letters
find: three consecutive terms of a geometric sequence, k, k+6, consecutive terms

p, q, r in a geometric sequence: q/p = r/q, so **q² = pr**.

## Prove the sum formula
find: proof of the sum of a geometric series, prove Sn = a(1-r^n)/(1-r)

1. Sₙ = a + ar + ar² + ... + arⁿ⁻¹
2. rSₙ = ar + ar² + ... + arⁿ
3. Take away: Sₙ − rSₙ = a − arⁿ, all others cancel
4. Sₙ(1 − r) = a(1 − rⁿ), then divide by 1 − r (r is not 1).

## Go on
[Geometric Sequence](search:geometric sequence)
[Equation with Logs](solve:Equation with Logs)
[Sequence Models](note:D6)
