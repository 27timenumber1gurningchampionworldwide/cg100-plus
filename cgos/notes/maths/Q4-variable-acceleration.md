ref: aqa Q4, edexcel M7.4
group: aqa Q: Kinematics, edexcel M7 Kinematics
find: variable acceleration calculus in kinematics differentiate displacement integrate velocity acceleration function of time v = ds/dt a = dv/dt vector r
find: find when the particle is at rest, find the total distance travelled in the first 4 seconds, find the maximum speed, find the position vector at time t

# Variable Acceleration

```fig 74
box 6 24 92 26 "displacement" fill:blue
box 140 24 80 26 "velocity" fill:green
box 262 24 88 26 "acceleration" fill:red
arrow 100 30 138 30
arrow 222 30 260 30
arrow 138 44 100 44
arrow 260 44 222 44
text 178 10 "differentiate →" c bold
text 178 64 "← integrate, + c" c bold
```
$$v=dr/dt$$ learn
$$a=dv/dt=d^2r/dt^2$$ learn
- **At rest:** v = 0. **Greatest speed:** look where a = 0, and at the ends.
- **Going back up:** find c each time from what is known, such as "at rest at t = 0".
! suvat is **wrong** here: a is not constant.

## Worked example
find: total distance, turns round, displacement, split the integral

**v = 3t² − 12t + 9 (m s⁻¹), 0 ≤ t ≤ 4, at O when t = 0**
1. **At rest:** 3(t − 1)(t − 3) = 0: t = 1 and t = 3
2. **a** = 6t − 12. At t = 1: −6 m s⁻²
3. **Displacement:** s = t³ − 6t² + 9t + c, and c = 0
4. s(0) = 0, s(1) = 4, s(3) = 0, s(4) = 4
5. Displacement after 4 s: **4 m**
6. **Distance:** 4 + 4 + 4 = **12 m**. It turned round at t = 1 and at t = 3.
! ∫v dt from 0 to 4 is the displacement, not the distance, when v changes sign.

## With vectors
find: moving parallel to each other, moving parallel to a vector, differentiate a vector, r in terms of i and j, integrate a vector, constant vector

Do it for i and j on their own.
**r = t³i + (2t² − 3)j:** v = 3t²i + 4tj, a = 6ti + 4j.
At t = 1: v = 3i + 4j, speed 5 m s⁻¹.
Integrating: the constant is a **vector**, c = pi + qj.
**Moving parallel** to each other: their **velocities** are multiples, so the i parts and the j parts are in the same ratio.
**Moving north-east:** the i and j parts of v are equal and positive.

## Go on
[Variable Acceleration](solve:Variable Acceleration)
[Motion with Vectors i, j](solve:Motion with Vectors i, j)
[Constant acceleration](note:Q3)
