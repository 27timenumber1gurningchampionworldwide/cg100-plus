ref: aqa SD7, edexcel FS2 2.4, ocr 5.03, mei SR19b
group: Statistics: Continuous Variables, edexcel FS2: Continuous Variables
option: Statistics, edexcel FS2
find: rectangular distribution continuous uniform distribution U(a,b) mean variance proof rounding error
find: prove that the variance of the rectangular distribution is (b-a)^2/12, state the distribution

# Rectangular Distribution

The same density everywhere between a and b (also called **continuous uniform**):
$$f(x)=1/(b-a)$$
> E(X) = ½(a + b)
> Var(X) = (b − a)²/12
@ aqa
Learn all three.
@ edexcel ocr
All three are given.
@ mei
The mean and variance are given.
@ all
```fig 84
line 30 66 330 66
box 90 26 170 40 "area 1" blue fill:blue
text 90 76 "a" c
text 260 76 "b" c
text 84 26 "1/(b − a)" r
line 175 66 175 20 red dash
text 175 12 "mean" red c
```

## Probability
Just **width × height**. X on 2 to 10: P(X > 7) = 3/8.
F(x) = (x − a)/(b − a) between a and b.

## When is it a model?
find: rounding to the nearest, waiting time for a bus

+ Every value between a and b equally likely.
- A length given to the nearest cm: the error lies between −0.5 and 0.5, SD = 1/√12 = 0.289 cm.
- A bus every 12 minutes, you come at a random moment: the wait is 0 to 12.

## Prove the mean
1. ∫x/(b − a) dx = (b² − a²)/(2(b − a))
2. = (b + a)/2, as b² − a² = (b − a)(b + a)

## Prove the variance
1. E(X²) = (b³ − a³)/(3(b − a)) = ⅓(a² + ab + b²)
2. Var(X) = ⅓(a² + ab + b²) − ¼(a + b)²
3. = (1/12)(4a² + 4ab + 4b² − 3a² − 6ab − 3b²)
4. = (1/12)(a² − 2ab + b²) = **(b − a)²/12**
+ The standard deviation is its root: (b − a)/√12.

## Go on
[Work one out](solve:Further: Uniform Distribution)
[Discrete uniform](search:discrete uniform)
