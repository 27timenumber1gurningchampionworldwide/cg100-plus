ref: aqa G1, edexcel 7.1, ocr 4.09a, mei Pp1
group: Polar Coordinates
find: polar coordinates pole initial line convert polar to cartesian equation r theta conversion
find: find the cartesian equation of the curve with polar equation, find a polar equation of the curve

# Polar Coordinates

(r, θ): **r** is the distance from the **pole** O, **θ** the angle from the **initial line**, anticlockwise, in radians.
```fig 104
line 40 90 230 90 thick
line 40 90 180 20 blue thick
dot 180 20
text 188 14 "P (r, θ)"
text 100 48 "r" blue bold
line 180 20 180 90 grey dash
arc 40 90 40 0 27
text 88 82 "θ"
text 100 100 "x = r cos θ" 
text 188 58 "y = r sin θ"
text 28 100 "O"
text 240 90 "initial line" grey
```
> x = r cos θ, y = r sin θ, r² = x² + y², tan θ = y/x (learn)

## Polar to Cartesian
find: convert polar equation to cartesian

Aim for r cos θ, r sin θ and r². Multiplying by r often helps.
1. r = 4 cos θ
2. r² = 4r cos θ
3. x² + y² = 4x, so (x − 2)² + y² = 4: a circle, centre (2, 0), radius 2
| Polar | Cartesian |
|---|---|
| r = 3 sec θ | r cos θ = 3: x = 3 |
| r = 2 cosec θ | y = 2 |
| r² = sec 2θ | r²(cos²θ − sin²θ) = 1: x² − y² = 1 |
| r = 6/(1 + cos θ) | r = 6 − x, y² = 36 − 12x |

## Cartesian to polar
Put r cos θ for x, r sin θ for y. x² + y² = 6y: r² = 6r sin θ, so r = 6 sin θ.
- tan θ = y/x has two answers. Look which quarter the point is in: (−1, −1) is θ = −3π/4, not π/4.

## One point, many names
find: negative r, polar coordinates not unique

θ and θ + 2π are the same direction, and the pole is r = 0 with any θ.
@ aqa
If r is negative, go |r| the **opposite** way: (−2, π/6) is the point (2, 7π/6).
@ all

## Go on
[Work one out](solve:Further: Polar Curve)
[Sketches](note:G2)
