ref: aqa SE1, edexcel FS1 6.1, ocr 5.06a, mei SH1
group: Statistics: Chi-Squared Tests, edexcel FS1: Chi-Squared Tests
option: Statistics, edexcel FS1
find: mei SH2 Sb16
find: chi-squared test chi squared association independence contingency table expected frequency observed degrees of freedom Yates correction sources of association aqa SE2 SE3 SE4 SE5 kai squared
find: test at the 5% level whether there is an association between, interpret the main source of association

# Chi-squared: Association

$$χ^2=∑((O-E)^2/E)$$ 
@ aqa
Given. **E = row total × column total ÷ grand total** and the degrees of freedom are not.
@ edexcel ocr mei
**E = row total × column total ÷ grand total.**
@ all
Degrees of freedom = **(rows − 1)(columns − 1)**.

## Worked example
Transport of 150 people in two towns:
| O (E) | Bus | Car | Walk | |
|---|---|---|---|---|
| Town A | 20 (20) | 30 (20) | 10 (20) | 60 |
| Town B | 30 (30) | 20 (30) | 40 (30) | 90 |
| | 50 | 50 | 50 | 150 |

1. H₀: there is **no association** between town and transport. H₁: there is an association.
2. E for A, bus: 60 × 50 ÷ 150 = 20
3. χ² = 0 + 100/20 + 100/20 + 0 + 100/30 + 100/30 = **16.7**
4. ν = 1 × 2 = 2, critical value at 5%: 5.991
5. 16.7 > 5.991: reject H₀. There is evidence of an association between town and transport.
! H₀ the wrong way round. H₀ is always **no** association.
! Percentages in the table. Only **frequencies** (counts).

## Small expected values
@ aqa
find: expected frequency less than 5, combine rows or columns

**Every E must be more than 5.** If not, join two rows or columns that belong together, and count ν from the **new** table.
@ edexcel
find: expected frequency less than 5, combine rows or columns

If an **E** is less than 5, join two rows or columns that belong together, and count ν from the **new** table.
@ ocr
find: expected frequency less than 5, combine rows or columns

If an **E** is less than 5, join two rows or columns that belong together, and count ν from the **new** table.
@ mei
find: expected frequency less than 5, combine rows or columns

If an **E** is small, cells are often joined. The question does it for you; count ν from the **new** table.
@ all
! Looking at O. It is E that counts.
@ aqa ocr

## 2 by 2: Yates
find: Yates' correction 2x2 table one degree of freedom

With ν = 1 make each difference smaller by ½:
$$χ^2=∑((abs(O-E)-0.5)^2/E)$$
| O (E) | Yes | No |
|---|---|---|
| A | 15 (10) | 5 (10) |
| B | 10 (15) | 20 (15) |

4.5² = 20.25: 2 × 20.25/10 + 2 × 20.25/15 = **6.75**, critical value at 5%: 3.841. Reject.
! Yates for a bigger table. Only for 2 by 2.
@ all

## Where does it come from?
find: identify the source of association, largest contribution

Look for the **largest** (O − E)²/E. Here Town A, car and walk, 5 each: "in Town A **more** people drive and **fewer** walk **than expected** if there were no association".
+ Name the cell, more or less, and "than expected".

## Go on
[Work one out](solve:Further: Association, χ² Test)
@ edexcel ocr mei
[Goodness of fit](note:FS1 6.1b)
@ all
