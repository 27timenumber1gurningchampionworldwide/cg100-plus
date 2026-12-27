ref: edexcel FP2 5.7, ocr 5.01a
boards: edexcel ocr
group: edexcel Number Theory, ocr Statistics: Probability
option: edexcel FP2, ocr Statistics
find: counting arrangements selections permutations combinations nPr nCr factorial subsets multiplicative principle together separated repeated letters ocr 5.01b 7.01c
find: how many ways can they be arranged, find the number of positive integers containing the digit, probability that no two are next to each other

# Counting

| | Order matters | Order doesn't |
|---|---|---|
| r out of n | **ⁿPᵣ** = n!/(n − r)! | **ⁿCᵣ** = n!/(r!(n − r)!) |

"And": **multiply**. "Or" (not both): **add**. "At least one": **all − none**.

## Which?
- Prizes 1st, 2nd, 3rd; codes; seats: order matters.
- Team, committee, hand of cards: it doesn't.
- Digits may repeat: nʳ.
- A set with n elements has **2ⁿ** subsets.

4-digit codes with at least one 0: 10⁴ − 9⁴ = **3439**

## Arrangements
find: letters repeated, together, not next to each other, in a circle

| | Ways |
|---|---|
| n in a row | n! |
| some alike: LETTER | 6!/(2! 2!) = 180 |
| two **together** among 5 | one block: 2 × 4! = 48 |
| two **not** together | 5! − 48 = 72 |
| no two of 3 girls together, 4 boys | 4! × ⁵P₃ = 1440: boys first, girls into the 5 gaps |
| n in a circle | (n − 1)! |

- "Not all together" isn't "no two together".

## Selections
find: at least two women on a committee

From 6 women, 5 men choose 4 with at least 2 women: ⁶C₂⁵C₂ + ⁶C₃⁵C₁ + ⁶C₄ = 150 + 100 + 15 = **265**
! ⁶C₂ × ⁹C₂: counts some of them twice.

## Probability
P = ways you want ÷ all ways. Count both with order, or both without.
LETTER at random, both T's together: 5!/2! = 60 of 180: **⅓**

## Two sets
n(A ∪ B) = n(A) + n(B) − n(A ∩ B).

## Go on
[Work one out](solve:Further: Counting, Arrangements)
