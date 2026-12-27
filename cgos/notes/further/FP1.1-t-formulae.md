ref: edexcel FP1 1.1
boards: edexcel
group: FP1: Trigonometry, Calculus
option: edexcel FP1
find: t formulae t = tan(theta/2) half angle tangent weierstrass substitution identities equations a cos x + b sin x = c edexcel FP1 1.2 1.3 2.5 universal substitution
find: use the substitution t = tan(x/2), show that using the t-formulae, find the exact value of the integral

# t-Formulae

With **t = tan(θ/2)**:
$$sin(θ)=(2t)/(1+t^2)$$ learn
$$cos(θ)=(1-t^2)/(1+t^2)$$ learn
$$tan(θ)=(2t)/(1-t^2)$$ learn
**Why:** tan θ is the double-angle formula. A right-angled triangle with sides 2t, 1 − t² has the hypotenuse 1 + t².

## Prove an identity
find: prove trig identity with t

Put t in, make one fraction, cancel.
(1 − cos θ)/sin θ = (1 + t² − 1 + t²)/(2t) = 2t²/(2t) = t = **tan(θ/2)**

## Solve an equation
find: solve a cos x + b sin x = c

2 cos x + 3 sin x = 3, 0 ≤ x < 2π
1. 2(1 − t²) + 6t = 3(1 + t²)
2. 5t² − 6t + 1 = 0, (5t − 1)(t − 1) = 0
3. x/2 = arctan t, for x/2 from 0 to π: arctan 1, arctan 0.2
4. x = **π/2** or **0.395**
! t doesn't exist at **x = π**. Test x = π in the first equation by itself. Here: −2 ≠ 3, so it isn't a solution.
+ If the t² disappear, x = π **is** a solution.

## Integrate
find: Weierstrass substitution integral 1/(a + b cos x)

$$dx=2/(1+t^2)*dt$$ learn
∫1/(5 + 4 cos x) dx from 0 to π/2:
1. 5 + 4 cos x = (9 + t²)/(1 + t²)
2. Limits: t from 0 to **1**
3. ∫2/(9 + t²) dt = (2/3) arctan(t/3)
4. = **(2/3) arctan(1/3)** = 0.215
∫cosec x dx = ∫(1/t) dt = ln|tan(x/2)| + c
! Old limits with the new variable.

## Go on
[Work one out](solve:Further: t=tan(x/2) Substitution)
[Inverse trig integrals](note:E5)
