ref: aqa C11, edexcel FP2 3.2, mei Xm3
boards: aqa edexcel mei
option: edexcel FP2, mei Extra Pure
group: Matrices
find: mei Xm4
find: diagonalise diagonal matrix M=UDU^-1 power of a matrix M^n P^-1AP diagonal form eigenvectors orthogonal symmetric
find: find a matrix U and a diagonal matrix D such that, hence find M^n in terms of n

# Diagonalising, Powers

$$M=UDU^(-1)$$ learn
**U** has the eigenvectors as its columns. **D** has the eigenvalues on its diagonal, **in the same order**.

## Powers
$$M^n=UD^nU^(-1)$$ learn
D is easy to raise: raise each number on the diagonal.
**Why:** (UDU⁻¹)(UDU⁻¹) = UD(U⁻¹U)DU⁻¹ = UD²U⁻¹, and so on.

## Worked example
$$M=[[3,1],[2,2]]$$
1. Eigenvalues 1 and 4, vectors (1, −2) and (1, 1)
2. $U=[[1,1],[-2,1]]$ $D=[[1,0],[0,4]]$
3. $U^(-1)=1/3*[[1,-1],[2,1]]$
4. $UD^n=[[1,4^n],[-2,4^n]]$
5. $M^n=1/3*[[1+2*4^n,4^n-1],[2*4^n-2,4^n+2]]$
+ Put n = 1 in: you must get M back.
! Eigenvalues in D in another order than the columns of U.

## n without end
find: limit of M^n as n tends to infinity

Look at each number λⁿ in Dⁿ: 1 stays **1**, |λ| < 1 goes to **0**, |λ| > 1 or λ = −1 has no limit. Eigenvalues 1 and ½:
$$D^n→[[1,0],[0,0]]$$
Then the limit is U times that times U⁻¹.

## When does it work?
find: can the matrix be diagonalised, distinct eigenvalues

Always when the eigenvalues are all different. With a repeated one you need enough independent eigenvectors to make U invertible.
@ edexcel
## Symmetric matrices
find: orthogonal diagonalisation, P^T A P, symmetric matrix normalised eigenvectors

If A = Aᵀ (symmetric), eigenvectors of different eigenvalues are perpendicular. **Normalise** them and put them in P. Then P⁻¹ = Pᵀ and
$$P^TAP=D$$
Check that P is orthogonal: PPᵀ = I.
@ all

## Go on
[Work one out](solve:Further: Eigenvalues, M=UDU⁻¹)
[Eigenvalues](note:C10)
