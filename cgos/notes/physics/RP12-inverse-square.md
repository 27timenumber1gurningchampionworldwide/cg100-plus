ref: 3.8.1.2
group: Nuclear physics
find: gamma inverse square law geiger count rate background required practical 12

# Gamma Practical

Test whether gamma intensity follows an **inverse square law**.
$$I=k/x^2$$

## Method
1. With the source far away, measure the **background** count for several minutes.
2. Put the gamma source a measured distance d from the Geiger tube.
3. Count for a fixed time, and repeat.
4. Do this for a range of distances.
5. Subtract the background rate from each count rate to get C.

## Graph
find: systematic distance error, intercept
The true distance is d + e, where e is unknown.
$$C=k/(d+e)^2$$
$$d=sqrt(k)/sqrt(C)-e$$
Plot d against $1/sqrt(C)$. A **straight line** supports the law, and the intercept is −e.

## Accuracy
+ count for longer where the rate is low: decay is **random**

## Safety
find: radiation hazard
- hold the source with **tongs**, pointed away from people
- keep it at a distance and for a short time
- return it to its lead-lined box
! forgetting to subtract the background
