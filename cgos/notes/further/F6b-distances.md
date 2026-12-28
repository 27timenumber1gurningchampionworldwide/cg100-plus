ref: aqa F6b, edexcel 6.5b, ocr 4.04h, mei Pv13
group: Further Vectors
find: shortest distance point to line point to plane between skew lines parallel lines perpendicular distance foot of the perpendicular reflection of a point in a plane ocr 4.04i 4.04j mei Pv16 Pv17
find: find the shortest distance between the lines, find the reflection of the point in the plane

# Distances in 3D

The shortest distance is always at **right angles**.
| From | To | Distance |
|---|---|---|
| P | plane r·n = d | \|p·n − d\| ÷ \|n\| |
| P | line a + λb | \|AP × b\| ÷ \|b\| |
| line a + λb | skew line c + μd | \|(c − a)·(b × d)\| ÷ \|b × d\| |

@ aqa
None is given: learn them, or work from a diagram as below.
@ edexcel
The point-to-plane distance is given. Learn the other two.
@ ocr mei
The skew-line and the point-to-plane distances are given; point to line only in 2D.
@ all

## Point to plane
P(1, 2, 3) and 2x − 2y + z = 4
|2 − 4 + 3 − 4| ÷ √(4 + 4 + 1) = 3/3 = **1**
**Foot and reflection:**
find: reflect a point in a plane, foot of the perpendicular

1. Line through P along n: (1, 2, 3) + λ(2, −2, 1)
2. Into the plane: −3 + 9λ = 0, λ = ⅓: the **foot** (5/3, 4/3, 10/3)
3. Go on as far again, λ = ⅔: the **reflection** (7/3, 2/3, 11/3)

## Point to line
find: foot of the perpendicular from a point to a line

```fig 90
line 20 76 330 40 blue thick
dot 60 71
text 56 86 "A"
dot 200 8 
text 208 8 "P"
line 60 71 200 8 grey dash
line 200 8 206 54 red thick
dot 206 54
text 210 68 "F"
text 214 30 "FP·b = 0" red
text 296 58 "b" blue bold
```
P(4, −1, 4), line (1, 0, 2) + λ(2, 1, 2)
1. F = (1 + 2λ, λ, 2 + 2λ), FP = (3 − 2λ, −1 − λ, 2 − 2λ)
2. FP·b = 0: 6 − 4λ − 1 − λ + 4 − 4λ = 0, λ = 1
3. F = (3, 1, 4), FP = (1, −2, 0), distance **√5**
+ The way with F also gives the foot and the reflection of P.

## Skew lines
find: shortest distance between two skew lines

(1, 0, 2) + λ(1, 1, 0) and (2, 3, 5) + μ(0, 1, 1)
1. b × d = (1, −1, 1), length √3
2. c − a = (1, 3, 3)
3. (1, 3, 3)·(1, −1, 1) = 1
4. Distance **1/√3**
+ The answer 0 means that they meet.

## Parallel lines
Take any point of one and find its distance to the other. (b × d = 0, so the skew formula fails.)

## Go on
[Work one out](solve:Further: 3D Lines and Planes)
[Vector product](note:F5)
