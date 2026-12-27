ref: edexcel FS1 7.1
boards: edexcel
group: FS1: Generating Functions
option: edexcel FS1
find: probability generating function pgf G(t) = E(t^X) G'(1) mean variance edexcel FS1 7.2 7.3 sum of independent random variables
find: find the probability generating function of X, use the pgf to find the variance, find the value of k

# Generating Functions

$$G(t)=E(t^X)=∑P(X=x)*t^x$$ given
The probability of X = k is the **coefficient of tᵏ**.
| From G | |
|---|---|
| G(1) | = **1**: finds k |
| G′(1) | = **E(X)** |
| G″(1) + G′(1) − (G′(1))² | = **Var(X)** |
| G(0) | = P(X = 0) |

The lines for E(X) and Var(X) are given.

## The four
find: pgf of binomial poisson geometric negative binomial prove

| X | G(t) |
|---|---|
| B(n, p) | (1 − p + pt)ⁿ |
| Po(λ) | e^(λ(t − 1)) |
| Geo(p) | pt/(1 − (1 − p)t) |
| NB(r, p) | (pt/(1 − (1 − p)t))ʳ |

All four are given, but a **proof** may be asked.
**Prove Poisson:** Σe^(−λ)λˣtˣ/x! = e^(−λ)Σ(λt)ˣ/x! = e^(−λ)e^(λt).
**Prove geometric:** Σp(1 − p)ˣ⁻¹tˣ is a geometric series, first term pt, ratio (1 − p)t.

## Worked example
G(t) = k(1 + 2t)³
1. G(1) = 27k = 1: k = **1/27**
2. P(X = 2): 3 × 4/27 = **4/9**
3. G′(t) = (6/27)(1 + 2t)², E(X) = **2**
4. G″(t) = (24/27)(1 + 2t), G″(1) = 8/3
5. Var(X) = 8/3 + 2 − 4 = **2/3**
! Var = G″(1). It needs + G′(1) − (G′(1))².

## Sums
find: pgf of X + Y, aX + b

X, Y **independent**: the function of X + Y is the two **multiplied** (given).
aX + b: **tᵇ G(tᵃ)**
Po(λ) and Po(μ): e^(λ(t − 1))e^(μ(t − 1)) is the function of Po(λ + μ). Same function, same distribution.

## Go on
[Work one out](solve:Further: Generating Function)
[Geometric](note:FS1 3.1)
