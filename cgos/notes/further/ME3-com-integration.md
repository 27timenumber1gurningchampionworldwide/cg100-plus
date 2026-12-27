ref: aqa ME3, edexcel FM2 3.1, ocr 6.04d, mei MG7
group: Mechanics: Centres of Mass, Moments, edexcel FM2: Centres of Mass, Statics
option: Mechanics, edexcel FM2
find: mei MG6 MG8 MG9 MG10
find: centre of mass by integration lamina solid of revolution region under a curve rotated about the x-axis aqa ME4 edexcel FM2 3.2 derive hemisphere cone
find: use integration to show that the centre of mass is, find the coordinates of the centre of mass of the lamina

# Centre of Mass: Integrals

| Uniform | From the y-axis | From the x-axis |
|---|---|---|
| area under a curve | ∫xy dx ÷ ∫y dx | ½∫y² dx ÷ ∫y dx |
| solid, turned about the x-axis | ∫xy² dx ÷ ∫y² dx | 0 |

Learn them, or make them from strips. The π of the solid cancels.

## Why
find: derive using strips, elementary strip

A thin strip: area y δx, its centre at (x, **½y**). So the moments are x × y δx and ½y × y δx. Add them up and divide by the whole area.
A thin disc: volume πy² δx, centre at (x, 0).

## A lamina
Under y = x² from 0 to 2:
1. Area ∫x² dx = 8/3
2. ∫x × x² dx = 4: 4 ÷ (8/3) = **1.5**
3. ½∫x⁴ dx = 16/5: (16/5) ÷ (8/3) = **1.2**
! Leaving out the ½ for the height.

## A solid
y = √x from 0 to 4 turned about the x-axis:
1. ∫y² dx = ∫x dx = 8
2. ∫xy² dx = ∫x² dx = 64/3
3. (64/3) ÷ 8 = **8/3** from O

@ edexcel ocr mei
## Turned about the y-axis
find: centre of mass solid of revolution rotated about the y-axis

Now everything goes with y: from the x-axis **∫yx² dy ÷ ∫x² dy**, limits in y.
y = x² from y = 0 to 4: ∫y × y dy = 64/3, ∫y dy = 8, so **8/3** above O.
@ all

## Prove the hemisphere
find: show the centre of mass of a hemisphere is 3r/8, cone h/4

y² = r² − x², x from 0 to r:
1. ∫(r² − x²) dx = 2r³/3
2. ∫x(r² − x²) dx = r⁴/4
3. (r⁴/4) ÷ (2r³/3) = **3r/8**
**Cone:** y = rx/h from the tip: ¾h from the tip, so ¼h from the base.
@ edexcel

## Density that changes
find: rod with variable density

A rod with mass m(x) a metre: ∫x m(x) dx ÷ ∫m(x) dx.
@ all

## Go on
[Work one out](solve:Further: Centre of Mass, Curve)
[Composite bodies](note:ME1)
