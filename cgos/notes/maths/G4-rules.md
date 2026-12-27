ref: aqa G4, edexcel 7.4
group: aqa G: Differentiation, edexcel 7 Differentiation
find: product rule quotient rule chain rule function of a function connected rates of change dy/du inverse function derivative dx/dy
find: differentiate x^2 sin x, differentiate (3x+1)^5, differentiate ln(x^2+1), the radius increases at a rate of, rate of change of volume

# Product, Quotient, Chain

**Product**, y = uv:
$$dy/dx=u*dv/dx+v*du/dx$$ learn
**Quotient**, y = u/v:
$$dy/dx=(v*du/dx-u*dv/dx)/v^2$$ given
**Chain**, y depends on u, u on x:
$$dy/dx=dy/du×du/dx$$ learn

## Which rule?
find: when to use the chain rule or product rule, recognise

| It looks like | Rule | Example |
|---|---|---|
| two things **times** | product | x² sin x |
| a **fraction** | quotient | eˣ/(x + 1) |
| something **inside** | chain | (3x + 1)⁵ |

## Chain rule
find: derivative of the outside times derivative of the inside, bracket to a power, e to the power of x squared, sin squared x

**The outside, with the inside left alone, × the derivative of the inside.**
| y | dy/dx |
|---|---|
| (3x + 1)⁵ | 5(3x + 1)⁴ × 3 |
| e^(x²) | 2x e^(x²) |
| ln(x² + 1) | 2x/(x² + 1) |
| sin²x | 2 sin x cos x |
| √(4 − x²) | −x/√(4 − x²) |
**ln f(x)** always gives **f'(x)/f(x)**.
! sin²x is (sin x)²: the outside is the square. sin(x²) has the sin outside: 2x cos(x²).

## Product and quotient
find: worked examples, factorise the answer, stationary point of x e^x

**y = x²e³ˣ:** u = x², v = e³ˣ
dy/dx = x² × 3e³ˣ + 2x × e³ˣ = **xe³ˣ(3x + 2)**
**y = x/(x² + 1):** (1(x² + 1) − x × 2x)/(x² + 1)² = **(1 − x²)/(x² + 1)²**
! The order at the top of the quotient rule matters: v × du/dx comes first.
+ Take out the common factor when you then need dy/dx = 0. eˣ is never 0.

## Connected rates of change
find: rate of change of radius, area, volume with time, dV/dt, sphere, balloon, cone, water level

**A sphere's volume grows at 50 cm³/s. How fast does r grow when r = 5 cm?**
1. Known: dV/dt = 50. Asked: dr/dt
2. V = (4/3)πr³, so dV/dr = 4πr² = 100π
3. dr/dt = dr/dV × dV/dt = (1/(100π)) × 50
4. = **0.159 cm/s**
+ Line 3 is the chain rule: write it with the letters first.
! "Decreasing at 3" means the rate is **−3**.

## Turn it over
find: dx/dy, derivative of inverse function, derivative of arcsin x, x given in terms of y

$$dy/dx=1/(dx/dy)$$ learn
**x = sin y:** dx/dy = cos y, so dy/dx = 1/cos y = 1/√(1 − x²). That is the derivative of arcsin x.

## Go on
[Connected Rates of Change](solve:Connected Rates of Change)
[Implicit and parametric](note:G5)
[Search: differentiate](search:differentiate)
