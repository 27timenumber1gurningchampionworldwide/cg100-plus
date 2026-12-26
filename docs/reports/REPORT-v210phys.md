# A-level Physics for Edexcel (9PH0) and OCR A (H556)

Branch `v210phys`, on top of `sci-boards`. Issue #174. A board is a setting of the Physics that was there: one tool serves every board, and the board's
list, names, letters, data sheet and method lines are lines in tables (`cgos/src/sci_phys.c`). AQA (7408) keeps its 124 tools, words, answers and searches.

![Edexcel](../shots/v210phys/topics-edexcel.png) ![OCR A](../shots/v210phys/topics-ocr.png) ![a practical's graph](../shots/v210phys/graphs-setup.png)
![collision in 2D](../shots/v210phys/collision-2d.png) ![two cells](../shots/v210phys/two-emfs.png) ![capacitors](../shots/v210phys/capacitors.png)

## What each board has

| | Edexcel | OCR A |
|---|---|---|
| Tools | 100 | 107 |
| Data sheet | the list of data, 2022 | the Data, Formulae and Relationships booklet, 2025 |
| Only there | Viscosity (Stokes), Lens Equation, Lenses in Contact, Pulse-Echo, Parallax without parsecs, Gamma Absorption | Capacitors Together, Stopping Distance, Ultrasound Doppler, Oscilloscope |
| In both | Graphs of Mechanics, Circuits, Waves, Gas and Decay (what a practical's gradient stands for), Base Units, Collisions in 2D, Upthrust and Floating, Drift Velocity, Potentiometer Wire, Intensity, two sources in EMF, Internal R; decay and capacitor discharge worked in steps | the same |

## What differs

- **Values.** Each comes from the board's own sheet, its page in a comment. One the sheet doesn't have starts empty and is asked for: H₀ at both; R, NA and
  the neutron's mass at Edexcel; Wien's constant at OCR. 1 u in MeV is worked out from the board's own u, c and e, not taken as 931.5. Pure changes of unit are
  done, Edexcel's parsec among them.
- **One reading's uncertainty.** Edexcel: half the resolution; OCR: the whole one. The row says which, the board's first, and it can be changed.
- **Names and letters.** Standing Waves, Black Body Radiation, mass deficit, w for a fringe's width at Edexcel; X-ray Attenuation, fringe separation x, ε and
  KE at OCR; H₀ at both.
- **Method lines.** pV=NkT at Edexcel, pV=nRT=NkT at OCR; sizes at Edexcel and the minus of g and F as vectors at OCR; energies in J with the masses in kg.

## Left out, and why

- Quarks and conservation laws (N10): a table to look things up in, not a form with an unknown. It fits none of the forms there are.
- Tools stay listed where a course might need them: Two Wires One Bar, Thermistor, LED resistor, Velocity Selector and Double Slit for Edexcel, the Rotating
  Coil for both, Black Hole for OCR.
- AQA's options (engineering, turning points, electronics, most of medical and astrophysics) aren't listed where the course has nothing of them.
- Two things of AQA's seen on the way, in a tool all three share, so not mended here. Uniform Field with a typed charge of -1.60×10⁻¹⁹ C writes
  (-1.60×10⁻¹⁹)×200=3.2×10⁻¹⁷: the answer is right, the line's sign isn't. And that row's first unit is e: 1.6×10⁻¹⁹ typed there without changing the unit is
  taken as 1.6×10⁻¹⁹ e, with no word about it, and the force comes out 5.1×10⁻³⁴ N.

## Checked

- `cgos/tests/v210phys_check.py`: 382 cases of our own with our own numbers. The expected values are worked out in that file from the definitions (arithmetic, and
  halving an interval where there is no formula for the unknown), never taken from the program: each quantity as the unknown, other units, zero, negative, impossible,
  too little filled in. With AQA's cases run again at each board, 1003 of the 1537 physics cases are at Edexcel or OCR. A table with an entry
  typed over was done by hand.
- `aqa-same` against `sci-boards`: 9117 screens, lists and searches, 0 different.
- Every own case drawn to its end in English: no text over another, none off the screen; every choice of every form fits its row. Setups and results looked at in Light and Dark.
- French, Spanish, Portuguese, Italian and Dutch: no text without a translation, every name and choice on one line. Some rows with an old long name
  (`Constante de desintegración`) still touch a long value, as they do for AQA.
- `searchtest` gives the same 693 lines as `sci-boards`, the failures too.
- Not run on a calculator, and no real papers yet.
