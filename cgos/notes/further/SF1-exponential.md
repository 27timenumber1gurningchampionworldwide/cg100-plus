ref: aqa SF1, ocr 5.03a2
boards: aqa ocr
group: Statistics: Exponential Distribution
option: Statistics
find: exponential distribution lambda e^(-lambda x) waiting time between Poisson events mean 1/lambda variance proof memoryless aqa SF2 SF3 SF4
find: prove that the mean of the exponential distribution is 1/lambda, find the probability that the time until the next is more than

# Exponential Distribution

The **time between** events that happen at random at an average rate λ.
@ aqa
$$f(x)=λ*e^(-λ*x)$$ learn
@ ocr
$$f(x)=λ*e^(-λ*x)$$ given
@ all
> F(x) = 1 − e^(−λx), for x ≥ 0
> **P(X > x) = e^(−λx)**
Mean 1/λ, variance 1/λ², SD 1/λ.
@ ocr
The mean and variance are given too.
@ all
```fig 92
slider L 1 0.5 2 0.5 "λ"
view 40 4 300 84 -0.2 5 -0.15 2.1
axes "x" "f(x)"
plot L*e^(-L*x) 0 4.8 blue thick fill:blue
```

## When is it a model?
+ Events happen independently, at random, at a constant average rate; X is the time (or distance) to the **next** one.
+ Mean and standard deviation of the data are about equal.

## The link with Poisson
find: intervals between Poisson events, number of events in an hour

λ events an hour, Po(λ) → time between them, in **hours**, exponential with the same λ.
Calls: 3 an hour.
1. More than 30 minutes until the next: e^(−3 × 0.5) = **0.223**
2. Less than 20 minutes: 1 − e^(−3 × ⅓) = **0.632**
3. Mean time 1/3 hour = 20 minutes
! Minutes with a rate per hour. Same unit for both.
! λ = 20 when the mean is 20 minutes. λ = **1/20**.

## Why
P(X > x) = P(no event in x) = Poisson with λx, 0 events = e^(−λx). So F(x) = 1 − e^(−λx); differentiate for f.

## Prove the mean
find: proof mean and variance exponential integration by parts

1. E(X) = ∫xλe^(−λx) dx from 0 to ∞
2. By parts: [−xe^(−λx)] + ∫e^(−λx) dx
3. The bracket is 0 at both ends (xe^(−λx) → 0)
4. = [−e^(−λx)/λ] = **1/λ**

## Prove the variance
1. E(X²) = [−x²e^(−λx)] + 2∫xe^(−λx) dx
2. = 0 + (2/λ) × E(X) = 2/λ²
3. Var(X) = 2/λ² − 1/λ² = **1/λ²**
+ Then SD = 1/λ.

## Median, no memory
Median: e^(−λm) = ½, m = ln 2 ÷ λ: less than the mean.
Having waited already makes no difference: P(X > a + b given X > a) = P(X > b).

## Go on
[Work one out](solve:Further: Exponential Distribution)
[Poisson](note:SB1)
