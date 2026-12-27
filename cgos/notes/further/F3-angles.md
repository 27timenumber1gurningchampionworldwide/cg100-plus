ref: aqa F3, edexcel 6.3, ocr 4.04c, mei Pv1
group: Further Vectors
find: scalar product dot product angle between two vectors lines planes line and plane acute angle normal
find: aqa F4, edexcel 6.4, ocr 4.04d, mei Pv6 Pv10 Pv15, perpendicular vectors find the value of a, find the acute angle between the line and the plane

# Scalar Product, Angles

$$a·b=abs(a)*abs(b)*cosθ$$ learn
a·b = a₁b₁ + a₂b₂ + a₃b₃. **a·b = 0** means perpendicular (a, b not 0).

## Which angle?
| Between | Use |
|---|---|
| two lines | their directions, cos θ |
| two planes | their **normals**, cos θ |
| a line and a plane | direction and normal, **sin θ** |

Take the modulus of the scalar product: that gives the **acute** angle.
```fig 104
poly 20 90 190 90 230 58 60 58 fill:blue blue
arrow 120 74 120 6 red thick
text 126 12 "n" red bold
arrow 120 74 190 14 green thick
text 196 14 "b" green bold
line 120 74 200 74 grey dash
arc 120 74 26 0 40
text 154 62 "θ"
arc 120 74 34 40 90 red
text 114 44 "90° − θ" red r
text 236 14 "With the normal"
text 236 30 "it is 90° − θ, so"
text 236 50 "sin θ ="
text 236 66 "|b·n| ÷ (|b||n|)" bold
```

## Worked example
b = (1, 2, 2), n = (2, 3, 6)
1. b·n = 2 + 6 + 12 = 20
2. |b| = 3, |n| = 7
3. 20/21: as two **lines**: θ = cos⁻¹(20/21) = 17.8°
4. As a line and a **plane** with normal n: θ = sin⁻¹(20/21) = 72.2°
! Giving 17.8° for the line and the plane. That is the angle with the normal.

## Perpendicular, parallel
find: find the value of p such that the vectors are perpendicular

(2, p, 1)·(3, −1, 4) = 0: 6 − p + 4 = 0, p = 10.
**Parallel:** one is a multiple of the other.
@ aqa
The **resolved part** of a in the direction of b is a·b/|b| (given).
@ all

## Go on
[Work one out](solve:Further: 3D Lines and Planes)
[Vector product](note:F5)
