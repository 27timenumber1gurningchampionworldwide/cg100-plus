# REPORT mend7: the larger search panel meets the typeset Working

**v210bigsearch (with v210findit in it) is merged with `main`, which has v210working since. Both features are whole. Two faults of the Working came to light and are mended.**
Checked in the simulator and the emulator; nothing here has run on a real calculator.

## The faults

**1. The heading.** TOOLS > Show Working after `FMin(` or `FMax(` could say "Work out FMin(...)" where "Minimum, y = ..., 0 ≤ t ≤ 350" belongs. The command's name was compared without the 0 at its end, so
what lay behind it in memory decided. It is in `main` too, where it happened to go well. One line in `workview.c`; `opt1test` holds it (it failed before, passes now).

**2. Old letters when memory is short.** A form's result keeps Casio's letters when less than 256 KB can be freed. In a dark theme with Menu Animations, with a Computer Science and a Discrete tool opened
before, de Moivre's result fell to that: the answer was right, the page looked like 2.0. `main` was a few KB from it, and the two features together went over. Before a form opens, CG100+ closes parts of
other subjects until there is room; that sum (`trim()` in `parts.c`) didn't know about the letters. It left 228 KB in the worst case. It now keeps 48 KB more:

| de Moivre after two subjects, dark | `main` | merged | now |
|---|---|---|---|
| KB to spare at the result | 288 | 279 | 441 |

Adding the whole 256 KB was tried first and refused: Casio's apps were closed too, and opening one again cost 50 ms. They have 107 KB in hand, so with 48 none is closed.
`partstest` and `partsgiactest` found it and hold it.

## How the conflicts were settled

- **Languages** (es, fr, it, nl, pt): every row of both sides, one row a key. Only "Differentiate from first principles" was on both; `main`'s translation is kept (Dutch differed by its verb's form).
- **`x_eqx.c`**: the result's Tools list is one of ours (`popup_list_own`) and keeps the result behind it, as the Working needs.
- **Nine suites**: both imports, `said` (what a Working says) and `searchlist` (where the search's list is).
- **Recorded screens** (`opt1_screens.txt`, `pfix1test_frames.txt`): screen by screen, the side that changed it; the merged build then had to draw exactly that. Three did not:
  one was the first fault above, and two are the same keys choosing another row of the new search, so another form is open: v210bigsearch's picture, looked at.
- **Counts**: none lower. `latetest` 3,816 (3,813 and 3,814 before the merge).

## Five numbers of v210perftest are recorded again

Each branch alone stays within what the suite allows (32 KB); together they don't. Measured with the three builds, KB left at the least:

| | recorded | `main` | v210bigsearch | merged |
|---|---|---|---|---|
| Slope Field | 781.4 | 751.6 | 764.3 | 733.8 |
| Slope Field, OLED | 443.5 | 413.8 | 426.4 | 396.0 |
| Practise | 1920.3 | 1890.5 | 1896.9 | 1865.9 |
| Further Maths | 1234.2 | 1227.1 | 1218.6 | 1201.9 |

The merged loss is the two losses added up, to within 2 KB for the first three and 10 KB for Further Maths. No request for memory was refused and the leak checks pass.

The fifth is a time: the Working in Practise, OLED, 92.9 ms (83.5 recorded, 84.0 on `main`). It depends on what the keys before it left in memory: with those keys pressed at another pace `main` takes
94.2 ms and this build 93.8. So the page is no slower.

The last step is `run.sh --touched` on the final commit; its result is in the job's closing message, as nothing is committed after it. Inbox: no notes. For Criftal: nothing found.
