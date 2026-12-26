ref: C9
boards: aqa
group: Matrices
find: factorise determinant row operations column operations factor theorem subtract columns common factor express as a product of linear factors
find: use row and column operations to factorise fully, show that (a-b) is a factor

# Factorise a Determinant

Subtract one row or column from another until it has a **common factor**, take the factor out, and repeat. Don't expand first.

## What changes the value
find: effect of row operations on the determinant

| Do | det |
|---|---|
| add a multiple of one row to another | the same |
| swap two rows | × −1 |
| take a factor k out of one row | k × the new one |
| two equal rows | 0 |

All of it works for columns as well.

## Worked example
Factorise Δ:
$$abs([[1,1,1],[a,b,c],[bc,ca,ab]])$$
1. New C2 = C2 − C1, new C3 = C3 − C1:
$$abs([[1,0,0],[a,b-a,c-a],[bc,c(a-b),b(a-c)]])$$
2. C2 = (b − a) × (0, 1, −c) and C3 = (c − a) × (0, 1, −b).
$$(b-a)(c-a)*abs([[1,0,0],[a,1,1],[bc,-c,-b]])$$
3. Expand along the top row: −b + c
4. Δ = (b − a)(c − a)(c − b) = **(a − b)(b − c)(c − a)**
+ Make two zeros in a row or column, then expand along it.
+ Write the operation beside each step: C2 − C1.

## Check it
Put in numbers: a = 1, b = 2, c = 3. The answer gives (−1)(−1)(2) = 2, and so does the determinant.
+ Degree: here every term has degree 3, so there are three linear factors.
+ If a = b makes two columns equal, (a − b) is a factor: that is the factor theorem.
! Changing two rows with each other in one step (R1 − R2 and R2 − R1 together). That gives 0 for nothing.

## Go on
[Work one out](solve:Further: Factorise a Determinant)
[Determinants](note:C5)
