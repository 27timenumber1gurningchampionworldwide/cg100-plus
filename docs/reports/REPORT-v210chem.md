# V210CHEM: A-level Chemistry for Edexcel (9CH0) and OCR A (H432)

The two boards are a setting of the subject that AQA has. `subject.c` still offers AQA only, so nothing changes on the calculator yet. In the simulator:
`SIM_NEWBOARDS=1 SIM_SUBJ=chemistry=ocr` (or `edexcel`).

## What each board has

| | AQA | Edexcel | OCR A |
|---|---|---|---|
| Tools | 64 | 73 | 70 |
| Not listed | | Time of Flight, Colour: ΔE=hf | Time of Flight, Precise Mr, Colour: ΔE=hf |
| Only here | | Total Entropy, ΔG and K, Mass Spectrum of X₂ | Gas Chromatogram |
| Both boards, not AQA | | Conc.-Time Graph, Rate-Conc. Graph, Half-Life and k, Temp.-Time Graph, Hess: Any Cycle, Formula from Ions, Ionisation Energies, NMR Peak Areas | the same |

## What differs in the tools they share

- **Data sheets:** R, the Avogadro constant, Ar values, infrared and NMR tables, indicators. Each value was compared with a picture of the page; the comments name
  document and page. The NMR ranges and Edexcel's Ar values, which one person had read from pictures, were read a second time: 0 of them differ.
- **Words:** standard emf (Edexcel) and standard cell potential (OCR), oxidation number, Calibration Curve (OCR), lattice energy (Edexcel) and lattice enthalpy (OCR),
  ΔSsystem (Edexcel), Arrhenius constant and pre-exponential factor, r.t.p. and RTP.
- **Weak acids:** the answer is the approximation that is taught, [H⁺]=√(Ka×c). When the exact pH differs at 2 decimal places, a line gives it and says that the
  approximation is poor there.
- **Atom economy:** divided by all the products.
- **More questions in tools that were there:** percentage error; the two closest titres when none are concordant (OCR's practical handbook); a rate or a time instead
  of k in a ln k graph; the volumes of a buffer's two solutions; a given indicator against the steep part; pKw (Edexcel); ions such as NH₄⁺ in Protons and Electrons;
  a gas volume from another substance in the equation.

## Choices worth knowing

- Conc.-Time Graph fits a line for order 0, 1 and 2 and names an order only if one fits within 5 % and the others clearly don't. Otherwise it says that the points don't show it.
- Ionisation Energies names a group from the first great jump. It was tried on the elements of the main groups from Li to Ba: the right group or "No clear jump" (Ga to Kr,
  and the d block).
- NMR Peak Areas takes a ratio of whole numbers up to 4 times the simplest one. With H in the molecule filled in it shares out exactly that number.
- Gas Chromatogram has the same sum as part of NMR Peak Areas, but is a tool of its own: a student looks for another thing.

## Left out

- Shapes and angles: not a calculation. Electronegativity, and the list of electrode potentials: the student has both in the data booklet in the exam.

## Checked

- 199 cases for the two boards. `cgos/tests/v210chem_check.py` works every expected value out from the definition with the constants typed from the data sheets; it doesn't
  read the program's output. Run alone it compares them with the cases.
- `scitest.py -b Chemistry` 1973 of 1973; `scitest`, `scitabletest`, `sciboardtest`, `v200langtest`, `v200langtexttest`, `v200subjtest`, `v200subjsearchtest`, `noparttest`,
  `homesearchtest`, `sizetest`, `critsubjectsfixtest` and the others that were run are at their numbers. `searchtest` is one below, as on main on this PC.
- AQA against `sci-boards`, `aqa-same`: 6742 comparisons for Chemistry, 0 different.
- Screens looked at in Light and Dark (some in `docs/shots/v210chem/`). Each case was drawn in five languages too.

## Sizes (bytes)

| | sci-boards | now |
|---|---|---|
| CGOS.g3a | 2016348 | 2020568 |
| CGCHEM.CGP | 65920 | 87272 |

The core grew by 4.1 KB: names and search words, which HOME's search needs while the part is not loaded.

With `main` 2.1, `sci-aqa-fixes` and `sci-aqa-chem` merged in (27 December): CGOS.g3a 2094520, CGCHEM.CGP 92176.

## After the independent check (tests/sci_chemind_cases.py)

- What AQA has too is mended in `sci-aqa-chem` (#188) and merged: the unit of A and k, the volume at equivalence's figures, titres, dilutions, pH values and elements that
  can't be, an Ea that doesn't fit two rate constants, a typed 0 that took a figure away.
- **Titration Curve and Buffer:** [H⁺]=Ka[HA]/[A⁻] stays the answer up to 0.2 pH from the exact value (at AQA 0.05), since it is what both boards teach. From 0.05 on, the
  exact pH stands in the working and "A poor approximation here" above the answer. Further off, the answer is the exact pH. Over 904 mixtures the greatest distance is 0.20.
- **Percentage error** says difference/accepted value. **Ionisation Energies** has numbered rows and names a missing energy. **Mass Spectrum of X₂:** the label of a low
  peak stands above the axis.
- Left as it is: the figures of [H⁺] from a pH, a convention.

## Not done, not known

- Not run on a calculator, nor in the emulator.
- In the other languages, a line under an answer that is longer than the screen stays English (on AQA too): the engine breaks it before it looks for the translation.
- In French, Italian and Dutch some long row names run into the value and its unit, with names that AQA has as well (Gibbs Free Energy, Moles).
- AQA, not changed here: in Arrhenius Equation the value of A runs into its unit when that is mol⁻¹ dm³ s⁻¹; in Gibbs Free Energy the choice
  "T where it is just feasible" is cut at the screen's edge.
