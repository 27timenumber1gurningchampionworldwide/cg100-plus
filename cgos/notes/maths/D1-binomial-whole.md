ref: aqa D1, edexcel 4.1
group: aqa D: Sequences and series, edexcel 4 Sequences and series
find: binomial expansion expand ascending powers of x coefficient factorial nCr pascal's triangle positive integer power binomal
find: find the first three terms, find the coefficient of x^3, find the value of k, term independent of x, constant term

# Binomial: Whole Number Power

**(a + b)ⁿ = aⁿ + ⁿC₁aⁿ⁻¹b + ⁿC₂aⁿ⁻²b² + ... + bⁿ**
Each term is **ⁿCᵣ × (first)ⁿ⁻ʳ × (second)ʳ**. The two powers always add to n.
**ⁿCᵣ** (key: [CATALOG], Probability) is
$$n!/(r!(n-r)!)$$ given
n! = n × (n − 1) × ... × 1, and 0! = 1. (n over r) in tall brackets, ⁿCᵣ and nCr all mean the same.

## Expand a bracket
find: find in ascending powers of x up to and including the term in x^2, first four terms

**First three terms of (2 − 3x)⁵**
| Term | Work out | |
|---|---|---|
| 1st | 2⁵ | 32 |
| 2nd | 5 × 2⁴ × (−3x) | −240x |
| 3rd | 10 × 2³ × (−3x)² | 720x² |
**32 − 240x + 720x²**
! Put the whole second part in brackets: (−3x)² is 9x², not −3x².
The numbers 1, 5, 10 are ⁵C₀, ⁵C₁, ⁵C₂. Pascal's triangle gives them too.

## One term only
find: coefficient of x^4, only one term needed, constant term, term independent of x

**The coefficient of x³ in (1 + 2x)⁸:** ⁸C₃ × 2³ = 56 × 8 = **448**.
**The constant term in (x + 2/x)⁶:** the powers of x must cancel.
1. A term is ⁶Cᵣ x⁶⁻ʳ (2/x)ʳ, so x has the power 6 − 2r.
2. 6 − 2r = 0, so r = 3.
3. ⁶C₃ × 2³ = 20 × 8 = **160**
! "Coefficient" is the number only. "Term" has the x.

## Two brackets
find: (1+x)(2-x)^5, coefficient in a product, expand and multiply

**Coefficient of x² in (3 + x)(1 + 2x)⁵**
1. (1 + 2x)⁵ = 1 + 10x + 40x² + ...
2. The ways to make x²: 3 × 40 and 1 × 10
3. **130**

## Find a letter
find: given that the coefficient of x^2 is 90 find k, find the values of n and a

**The coefficient of x² in (1 + kx)⁶ is 135. Find k.**
1. ⁶C₂k² = 15k² = 135
2. k² = 9, so **k = 3 or k = −3**. Look for a word such as "positive".
To find n: ⁿC₂ = n(n − 1)/2.

## Use it for a number
find: use your expansion to estimate 1.02^10, approximate value

To get 2.03⁵ from (2 + 3x)⁵: 3x = 0.03, so x = 0.01. Put that x into your terms.
The link to probability: P(X = r) for B(n, p) is one term of (q + p)ⁿ.

## Go on
[Binomial Expansion](solve:Binomial Expansion)
[Binomial: One Coefficient, Find k](solve:Binomial: One Coefficient, Find k)
[Power negative or a fraction](note:D1b)
[Practise: binomial](practise:Binomial Expansion)
