# V210BOARDS: exam boards in the engine of the science forms

The forms of Chemistry, Biology and Physics can now differ by exam board. Nothing changes on the calculator yet: subject.c still offers AQA only,
and each subject's own branch switches its boards on. `cgos/src/sci.h`, HOW TO ADD A BOARD, says how rows are written; this is why it is so.

## What was chosen

- **Marks inside the texts** (`"Titration" FOR_OCR "Acid-Base Titration"`), not a second table. The core keeps a copy of every form's name and
  search words; a mark costs it 2 bytes and the text, a table of its own 20 to 45 bytes a row. One rule holds for names, notes, rows, units, options,
  equations, pages and lines of working.
- **Numbers** in rows of the form (`SCI_BY`), **constants** in one table a subject (`.k`, with the Ar and the rounding rules of a sheet in it).
- **A course is a level at a board**, one bit of six. A GCSE lists only forms that have its mark. A GCSE subject is one more row of `subj[]` in sci.c with
  the same tables; its forms get numbers of their own, and `SCI_MAX` (512) has to rise then.
- **A copy when a form opens.** It has the course's texts and numbers, so the code that draws and works out did not change. It is freed when the form closes.
- **A form in two topics** by board is two rows with the same fields. Moving a row would have needed code in the lists, the numbers and the searches.

## Checked

- AQA against main 8fc148bc, `aqa-same`: every form as it opens, 3416 filled-in cases with their results, 1595 words in the searches (Maths at AQA and at
  Edexcel, and in the subject), lists, tables, and the forms as data: 18533 comparisons of pixels and texts, 0 different. A simulator with one letter
  changed gives differences.
- `scitest.py` 11374 of 11374 with the OS image; `sciboardtest.py` 217 of 217 (new). `scitabletest`, `v200subjtest`, `v200subjsearchtest`, `noparttest`,
  `lettertest`, `edxsearchtest`, `v200langtest`, `v200langtexttest`, `critsubjectsfixtest`, `v200notefindtest`, `homesearchtest` are at their numbers in public.txt.
- `latetest` found "pointers" that were small blocks already freed: the C library keeps those in a cache and doesn't overwrite them. The suite now runs its
  search for pointers without that cache.
- Below their numbers on this PC, on main as well: `searchtest` (690, not 691: the output is the same to the letter), `latetest` ("every pack was used").

## Sizes (bytes)

| | main | now |
|---|---|---|
| CGOS.g3a | 2012072 | 2015432 |
| CGCHEM.CGP | 65872 | 65924 |
| CGBIO.CGP | 45068 | 45096 |
| CGPHYS.CGP | 74320 | 74504 |
| CGGCSE.CGP | 229412 | 229412 |

The core grew by 3.4 KB; the aim was 2 KB. The copy of a form is about 1 KB of it, names and lists by board 1 KB, the search in notes 0.4 KB.
Static memory: 223 bytes.

## Not done, not known

- Not run on a calculator, nor in the emulator (`partstest` and `latecodetest` need it).
- `scitest.py -b` compares a form that is row for row AQA's by its answers and its working. A line of working that is wrong for a board but the same as
  AQA's is not found that way: the board's own cases have to ask for it.
- The factor of a unit that all subjects share (sci.c's `SU_` lists) is the same for every board. A subject that needs another writes its own list.
- On main today: Physics' Uniform Field with a negative charge writes `(-1.60x10^-19)x200=3.2x10^-17` in its working. The answer is right. Not changed here.
