ref: aqa B4, edexcel 2.4
group: aqa B: Algebra and functions, edexcel 2 Algebra and functions
find: simultaneous equations elimination substitution line and curve intersect intersection meet points of intersection touches simultanious
find: find the coordinates of the points where the line meets the curve, solve algebraically, show that the line does not meet

# Simultaneous Equations

**Two straight lines:** elimination, or the calculator's Equation app.
**A line and a curve:** make x or y the subject of the **line**, put it into the curve, solve the quadratic, then find the **other** letter.
+ Give answers in pairs: which y goes with which x.
! Put x back into the **line**. Using the curve can give extra answers.

## Worked example
find: line and circle, one linear and one quadratic

**Solve y = x + 1 and x² + y² = 25.**
1. x² + (x + 1)² = 25
2. 2x² + 2x − 24 = 0, so x² + x − 12 = 0
3. (x + 4)(x − 3) = 0, so x = −4 or x = 3
4. Into y = x + 1: **(−4, −3) and (3, 4)**
! (x + 1)² is x² + 2x + 1, not x² + 1.

## How many times do they meet?
find: tangent to the curve, touches, does not intersect, discriminant line and curve, number of points of intersection

```fig 112
view 10 6 110 88 -3 3 -1 6
plot x^2 -2.4 2.4 blue thick
plot x+2 -2.6 3 red
dot -1 1 3
dot 2 4 3
view 130 6 230 88 -3 3 -1 6
plot x^2 -2.4 2.4 blue thick
plot 2*x-1 0 3 red
dot 1 1 3
view 250 6 350 88 -3 3 -1 6
plot x^2 -2.4 2.4 blue thick
plot x-1 0 3 red
view
text 60 102 "> 0: two" c
text 180 102 "= 0: touches" c
text 300 102 "< 0: none" c
```
Put the line into the curve. The **discriminant** of that quadratic decides.
**Example: y = 2x + k is a tangent to y = x² + 3. Find k.**
1. x² + 3 = 2x + k, so x² − 2x + (3 − k) = 0
2. Touches once: 4 − 4(3 − k) = 0
3. **k = 2**

## Go on
[Discriminant: How Many Roots](solve:Discriminant: How Many Roots)
[Search: simultaneous](search:simultaneous)
[Circles and lines](note:C2)
