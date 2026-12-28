ref: aqa A1, edexcel 1.1
group: aqa A: Proof, edexcel 1 Proof
find: prove proof show that disprove statement true false odd even integer multiple consecutive
find: proof by deduction exhaustion contradiction counter example counterexample hence prove

# Proof

Four ways. The question often names one:
- **Deduction**: start from what you know, one true step after another.
- **Exhaustion**: check **every** case.
- **Counter example**: **one** value that breaks the statement.
- **Contradiction**: assume the **opposite**, reach something impossible.
+ End with a sentence that repeats what you were asked to prove.
! Trying a few numbers proves nothing. One number can only **dis**prove.

## Letters to start with
find: let n be an integer, sum of consecutive integers, divisible by, square of odd number

| In the words | Write |
|---|---|
| even | 2n |
| odd | 2n + 1 |
| consecutive integers | n, n + 1, n + 2 |
| consecutive odd | 2n − 1, 2n + 1 |
| a multiple of 3 | 3n |
| not a multiple of 3 | 3n + 1 or 3n + 2 |
| a rational number | a/b, integers, b ≠ 0 |
Say "where n is an integer". Two numbers that are not linked need **two** letters: 2m and 2n.

## Deduction
find: prove that the difference of squares of consecutive odd numbers is a multiple of 8, prove always positive

> Prove that the difference between the squares of two consecutive odd numbers is a multiple of 8.
1. Let them be 2n − 1 and 2n + 1, n an integer.
2. (2n + 1)² − (2n − 1)²
3. = (4n² + 4n + 1) − (4n² − 4n + 1)
4. = 8n
5. n is an integer, so 8n is a multiple of 8.
+ Take the factor out so that everybody sees it: 8(...), 2(...) + 1.

**"Prove it is always positive":** complete the square.
n² − 6n + 10 = (n − 3)² + 1. A square is never negative, so this is at least 1: positive for all n.

## Exhaustion
find: prove for all integers, check all cases, n cubed minus n, odd and even cases

A short list: work out every one. All integers: split them into **types**.
> Prove that n² + n is even for every integer n.
| n is | n² + n = n(n + 1) | so |
|---|---|---|
| even, 2k | 2k(2k + 1) | even |
| odd, 2k+1 | (2k+1)(2k+2) = 2(2k+1)(k+1) | even |
Every integer is even or odd, so every case is done.
+ Say why there are no other cases.

## Counter example
find: disprove, show that the statement is false, not true for all values

> Show that "n² + n + 41 is prime for every positive integer n" is false.
n = 40: 40² + 40 + 41 = 1681 = 41 × 41. It is not prime, so the statement is false.
+ Give the value, work it out **and** say why it breaks the statement.
Good ones to try: 0, 1, 2, negative numbers, fractions, √2.

## Contradiction
find: prove by contradiction, assume the opposite, suppose, contradicts

1. "**Assume** that ... " (the exact opposite).
2. Work until two things can't both be true.
3. "This is a **contradiction**, so the assumption is **false**, so ..." (the statement).

| To prove | Assume |
|---|---|
| there is no largest ... | there **is** a largest one, N |
| x is irrational | x = a/b in its lowest terms |
| if P then Q | P is true and Q is **false** |
| all n have it | **some** n does not have it |

## √2 is irrational
find: prove root 2 is irrational, root two root three, square root of two, irrationality, lowest terms common factor

```fig 118
step 1-
text 8 14 "Assume √2 = a/b, with no common factor."
step 2-
text 8 36 "a² = 2b², so a² is even, so a is even." blue
step 3-
text 8 58 "Let a = 2c: 4c² = 2b², so b² = 2c²." blue
step 4-
text 8 80 "b² is even, so b is even." blue
step 5-
text 8 102 "a and b are both even: common factor 2." red bold
step 1
cap Step 1: the opposite. "No common factor" is what will break.
step 2
cap Square both sides, multiply by b². An odd a has an odd square, so a is even.
step 3
cap Put a = 2c in and divide by 2.
step 4
cap The same reason as for a.
step 5
cap That contradicts step 1, so √2 is **not** a fraction: it is irrational.
```
The same way works for √3 and √5: say "is a multiple of 3" where this says "is even".

## Infinitely many primes
find: prove there are infinitely many prime numbers, infinity of primes, no largest prime, euclid

1. Assume there is a **finite** number of primes: p₁, p₂, ... , pₙ.
2. Let N = p₁p₂...pₙ + 1.
3. Dividing N by any prime in the list leaves **remainder 1**, so none of them divides N.
4. N is greater than 1, so it has a prime factor. That prime is **not in the list**.
5. Contradiction: the list had them all. So there are infinitely many primes.
! "N is prime." Not always: 2×3×5×7×11×13 + 1 = 30031 = 59 × 509. Say it has a prime factor that is not in the list.

## Rational and irrational
find: sum of rational and irrational number is irrational, prove that a+b is irrational

> r is rational and x is irrational. Prove that r + x is irrational.
1. Assume r + x is rational. Then r + x = a/b and r = c/d, all integers.
2. x = a/b − c/d = (ad − bc)/(bd), a fraction of integers.
3. So x is rational: a contradiction. So r + x is irrational.

## Signs
| Sign | Means |
|---|---|
| p ⇒ q | if p then q |
| p ⇔ q | each gives the other |
| ≡ | equal for every value: an identity |
| ∴ | therefore |
! x² = 9 ⇐ x = 3 is true. x² = 9 ⇒ x = 3 is **not**: x can be −3.

## Go on
[Proof, Counter Example](solve:Proof, Counter Example)
[Search: show that](search:show that)
