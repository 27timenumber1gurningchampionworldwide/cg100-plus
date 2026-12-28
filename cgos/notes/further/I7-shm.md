ref: aqa I7, edexcel 9.7, ocr 4.10f, mei Pc15
group: Differential Equations
find: edexcel FM2 4.2, mei Mv11 Mv12
find: simple harmonic motion shm oscillation amplitude period angular frequency displacement aqa I10 spring equation of motion maximum speed acceleration
find: show that the motion is simple harmonic, find the period and the amplitude, find the maximum speed

# Simple Harmonic Motion

$$ddot(x)=-ω^2*x$$ learn
Acceleration proportional to the distance from the centre and **towards** it.
> x = A cos ωt + B sin ωt
> Period T = 2π/ω. v² = ω²(a² − x²), a the amplitude

## See it
```fig 120
slider A 1.5 0.5 2 0.5 "Amplitude a / m"
slider W 2 1 3 0.5 "ω / s⁻¹"
clock Z 12.566
view 14 4 350 116 -0.6 12.6 -2.2 2.2
axes "t / s" "x / m"
plot A*cos(W*x) 0 12.4 blue thick
dot Z A*cos(W*Z) 5
```

## Which solution?
| At t = 0 | x = |
|---|---|
| at the end, at rest | a cos ωt |
| at the centre | a sin ωt |
| anywhere | A cos ωt + B sin ωt, a = √(A² + B²) |

A = x(0) and B = v(0)/ω.
@ ocr
Also R sin(ωt + φ). Both are given.
@ all

## Speed and time
find: maximum speed aω, maximum acceleration, time to travel from

| | |
|---|---|
| greatest speed | aω, at the centre |
| greatest acceleration | aω², at the ends |
| at the ends | v = 0 |

Amplitude 0.5 m, period π s:
1. ω = 2π/π = 2
2. Greatest speed 0.5 × 2 = 1 m s⁻¹
3. At x = 0.3: v = 2√(0.25 − 0.09) = **0.8 m s⁻¹**
4. From the centre to x = 0.25: 0.25 = 0.5 sin 2t, t = π/12 = **0.262 s**
! Degrees. ωt is in radians.

## Prove it is SHM: a spring
find: hooke's law T = kx, mass on a spring, two springs between fixed points, vertical spring equilibrium

A mass m hangs on a spring, T = k × extension.
1. At rest: mg = ke
2. A further x down: $m*ddot(x)=mg-k(e+x)$
3. = −kx, so $ddot(x)=-(k/m)*x$
4. **It is SHM with ω² = k/m**, about the rest position
Between two walls, a spring k on each side: moved x, one pulls k(e + x) back, the other k(e − x) on, so $m*ddot(x)=-2kx$ and ω² = 2k/m.
+ Measure x from the **equilibrium** position, and end with a sentence: "acceleration = −ω² × displacement, so SHM".

## Solve it
Auxiliary equation λ² + ω² = 0, λ = ±iω: hence cos and sin.

@ edexcel mei
## On an elastic string
find: elastic string slack part of the motion simple harmonic projected upwards, two springs

A string only pulls: it is SHM **while the string is stretched**, then free fall.
0.5 kg, natural length 1 m, λ = 49 N, pulled 0.25 m below the rest position:
1. At rest: 49e = 0.5 × 9.8, e = 0.1 m
2. $0.5*ddot(x)=0.5g-49(0.1+x)=-49x$
3. SHM, ω² = 98, a = 0.25
4. Slack at x = −0.1: v² = 98(0.25² − 0.1²), v = **2.27 m s⁻¹**
5. Then it rises v²/(2g) = 0.263 m more
+ a ≤ e: the string never goes slack, SHM all the time.
Two different springs between walls: ω² = (k₁ + k₂)/m.
@ mei

## Centre not at 0, pendulum
find: standard form substitution simple pendulum small angles

$ddot(x)=-ω^2*(x-c)$: put y = x − c, then SHM about x = c.
Pendulum: $ddot(θ)=-(g/l)*sin(θ)$. For **small** θ, sin θ ≈ θ: SHM, T = 2π√(l/g).
@ all

## Go on
[Put numbers in](solve:Further: Simple Harmonic Motion)
[With damping](note:I8)
