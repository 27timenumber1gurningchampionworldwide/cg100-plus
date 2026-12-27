ref: aqa E2, edexcel 5.2
group: aqa E: Trigonometry, edexcel 5 Trigonometry
find: small angle approximation approximations sin theta is approximately theta radians when theta is small
find: given that theta is small show that, use small angle approximations, state the value as theta tends to 0

# Small Angles

For a small θ in **radians**:
**sin θ ≈ θ**
**cos θ ≈ 1 − θ²/2**
**tan θ ≈ θ**
All three are given. The smaller θ, the closer: at 0.1 radians all three are within 0.4%.

```fig 112
view 20 8 180 100 0 1.6 0 1.6
axes "" ""
plot x 0 1.5 grey thick
plot sin(x) 0 1.57 blue thick
plot tan(x) 0 0.98 red thick
view
text 184 92 "θ"
text 196 22 "tan θ" red
text 196 44 "θ" grey
text 196 66 "sin θ" blue
text 196 84 "Near 0 all three are one line."
```

## Worked example
find: show that approximately equal, simplify the fraction, neglect powers

**θ is small. Show (1 − cos 4θ)/(θ sin 2θ) ≈ 4.**
1. cos 4θ ≈ 1 − (4θ)²/2 = 1 − 8θ²
2. sin 2θ ≈ 2θ
3. (1 − (1 − 8θ²))/(θ × 2θ) = 8θ²/2θ² = **4**
**A sum below:** (4 + sin 3x − 2cos 2x)/(1 + x) ≈ (2 + 3x + 4x²)/(1 + x). Factorise if you can, else (1 + x)⁻¹ ≈ 1 − x, multiply out and **leave out x²**: ≈ 2 + x.
! Put the **whole angle** in: (4θ)² = 16θ², not 4θ².
! In degrees all of this is wrong. 5° is 0.0873.

## Where it is used
- **First principles** for sin x and cos x: sin h/h → 1 and (1 − cos h)/h → 0 as h → 0.
- An equation for a small angle: 3 cos θ − 2 sin θ = 2.9 becomes 3 − 3θ²/2 − 2θ = 2.9, a quadratic. θ = 0.048.

## Go on
[First principles](note:G1)
[Search: small angles](search:small angles)
