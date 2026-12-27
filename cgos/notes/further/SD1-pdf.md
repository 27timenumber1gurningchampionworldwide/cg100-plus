ref: aqa SD1, edexcel FS2 2.1, ocr 5.03a, mei SR19
group: Statistics: Continuous Variables, edexcel FS2: Continuous Variables
option: Statistics, edexcel FS2
find: mei SR23
find: probability density function pdf continuous random variable mean variance median quartiles mode E(X) E(g(X)) aqa SD2 SD3 SD4 SD5 ocr 5.03b 5.03c 5.03d mei SR20 SR21 SR22 part discrete part continuous mixed distribution
find: show that k = , find the median of X, find E(X) and Var(X), find E(1/X)

# Density Functions

f(x) is a **pdf** if f(x) ≥ 0 and the whole area is 1. **Area = probability.**
> P(a < X < b) = ∫f(x) dx from a to b
> E(X) = ∫x f(x) dx, E(X²) = ∫x² f(x) dx
> Var(X) = E(X²) − (E(X))²

## Worked example
f(x) = ⅜x² for 0 ≤ x ≤ 2, and 0 otherwise.
```fig 100
view 40 6 260 86 -0.15 2.3 -0.1 1.7
axes "x" "f(x)"
plot 0.375*x^2 0 2 blue thick
plot 0.375*x^2 1 2 blue fill:blue
line 2 0 2 1.5 blue dash
tick x 1 "1"
tick x 2 "2"
view
text 270 46 "P(X > 1)" blue
```
1. Area: [x³/8] from 0 to 2 = 1, so it is a pdf
2. P(X > 1) = 1 − ⅛ = **⅞**
3. E(X) = ∫⅜x³ dx = **3/2**
4. E(X²) = ∫⅜x⁴ dx = 12/5
5. Var(X) = 12/5 − 9/4 = **3/20**
+ "Show that k = …": write ∫f(x) dx = 1.

## Median, quartiles, mode
find: median and quartiles of a continuous distribution, interquartile range

| | Solve |
|---|---|
| median m | area up to m = ½ |
| lower quartile | area = ¼ |
| upper quartile | area = ¾ |
| mode | where f(x) is greatest |

Median: m³/8 = ½, m = ∛4 = 1.59. Mode: 2 (at the end).
+ f in two pieces: first find the area of the first piece, to see where the median lies.

@ edexcel
## Skewness
find: describe the skewness, positive negative zero skew, justify

| | Order | Tail |
|---|---|---|
| **positive** | mode < median < mean | long to the right |
| **zero** | all equal, symmetrical | |
| **negative** | mean < median < mode | long to the left |

Here mean 1.5 < median 1.59 < mode 2: **negative** skew. Give the numbers, or a sketch, as the reason.
@ all

## Functions of X
> E(g(X)) = ∫g(x) f(x) dx
> E(aX + b) = aE(X) + b, Var(aX + b) = a²Var(X)
E(1/X) = ∫⅜x dx = ¾, not 1/E(X).

## Discrete or continuous?
find: P(X = x) is zero for a continuous variable, differences

- Discrete: single values, probabilities **add**.
- Continuous: P(X = a) = 0, so < and ≤ are the same. f(x) itself is **not** a probability; it may be above 1.
@ aqa

## Part discrete, part continuous
find: mixed random variable, distribution partly discrete

Sum for the separate values **plus** integral for the rest; together 1.
A wait X minutes at lights: P(X = 0) = 0.2, else f(x) = 0.4 for 0 < x ≤ 2.
1. Total 0.2 + 0.4 × 2 = 1
2. E(X) = 0 × 0.2 + ∫0.4x dx = **0.8**
3. E(X²) = ∫0.4x² dx = 16/15, Var(X) = 16/15 − 0.64 = **0.427**
@ all

## Go on
[Work one out](solve:Further: pdf f(x), cdf F(x))
[Cumulative F(x)](note:SD6)
