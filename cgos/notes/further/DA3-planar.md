ref: aqa DA3, ocr 7.02l
boards: aqa ocr
group: Discrete: Graphs
option: Discrete
find: planar graph Euler's formula v - e + f = 2 faces regions Kuratowski's theorem K5 K3,3 subdivision not planar aqa DA4 ocr 7.02m 7.02n
find: show that the graph is planar by redrawing it, use Kuratowski's theorem to show that the graph is not planar

# Planar Graphs

**Planar:** it **can** be drawn with no edges crossing. For a connected planar graph:
$$v-e+f=2$$ learn
f counts the faces, **also the outside one**.
```fig 100
size 9
step 1
node A 60 16
node B 170 16
node C 170 84
node D 60 84
edge A B
edge B C
edge C D
edge D A
edge A C
edge B D
nodes
cap K₄ with a crossing. Is it planar?
step 2
node A 60 16
node B 170 16
node C 170 84
node D 60 84
edge A B
edge B C
edge C D
edge D A
edge A C
curve 170 16 240 20 230 98 130 98 60 84
nodes
text 280 40 "v = 4, e = 6"
text 280 56 "f = 4"
cap BD goes round the outside: **planar**. 4 − 6 + 4 = 2
```

## Use the formula
12 edges, 7 faces, connected and planar: v = 2 + 12 − 7 = **7**.

## Too many edges?
find: prove that K5 is not planar, inequality e ≤ 3v - 6

Simple, connected, planar, v ≥ 3: every face has at least 3 edges, each edge has 2 sides, so 3f ≤ 2e. With the formula: **e ≤ 3v − 6**.
- K₅: v = 5, e = 10 > 9: **not planar**.
- No triangles (bipartite): 4f ≤ 2e, **e ≤ 2v − 4**. K₃,₃: 9 > 8: not planar.
! e ≤ 3v − 6 does not prove that a graph **is** planar.

## Kuratowski's theorem
find: Kuratowski K5 K3,3 subgraph subdivision

> A graph is planar **if and only if** it has no subgraph that is a subdivision of K₅ or K₃,₃.
**To show not planar:** 
1. Leave out edges, if needed.
2. Vertices of degree 2 on the way just count as points on an edge.
3. Name the two sets of three (K₃,₃), or the five (K₅), and say "a subdivision of".
**To show planar:** draw it without crossings.
+ K₅ needs five vertices of degree 4 or more, K₃,₃ six of degree 3 or more. Look at the degrees first.

## Go on
[Formula](form:Euler's Formula, v-e+f=2)
[K₅ and K₃,₃](note:DA5)
