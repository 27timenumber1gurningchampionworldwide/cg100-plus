# TeX Typing: the typed line in print letters (v210texin, for 2.1)

- **What it looks like:** with System > CG100+ > TeX Typing (Experimental) on, Calculate shows a line as a maths book prints it while you type it (italic x, upright sin, thin fraction bars, a tall ∫), and × is a centred dot. The keys, the answers and what is stored don't change.
- **What isn't covered:** the Solver, Equation's coefficients, the x of a table, the forms of Solve a Question, Distribution, Statistics, Spreadsheet, 3D and Conic Graphs keep Casio's letters and Casio's ×. A line with a vector or a matrix in it is in the new letters but keeps its ×.
- **Why it is still experimental:** nobody has seen it on a real calculator, the letters are thinner than Casio's, rows are 5 pixels taller, so a little less history fits, and the apps above don't match it yet.

![Lines, Casio's and the new ones](../shots/v210texin/1-lines.png)

In every picture the left one of a pair is before, the right one is with the switch on. The inbox note of 30 Dec 12:45 was followed: v210working was merged first and its letters are the ones used.

## A better path

The Solver and the forms could have it too, but only as whole pages: their labels ("Solve for", "Lower=") are Casio's bold letters, and one thin line among them looks like a mistake. That is a job of its own.

The padding in front of parts' variables (`parts.c`) is up to 4 KB for each open part. Packing them together would give back about 20 KB in every app and stop the memory numbers from jumping with each build. I left it alone: every part depends on it.

## How it is built

There is one tree for a line, one editor, and still two drawers: Casio's and the one the notes and Show Working use (`tex.c`). Three ways were compared:

| way | verdict |
|---|---|
| each app puts a scope round its own layout and drawing | **chosen**: a popup or a form can't get letters it wasn't laid out for |
| one flag for the whole app | leaks into every popup that is drawn over the app |
| a flag in each expression | has to be carried through every copy, and one that is lost shows as a mixed line |

The drawer got what only a typed line has: empty boxes, brackets still open, the Catalog's names, the cursor, the selection. It is the same source built twice: `texin.c` is `tex.c` for a typed line, in a part of its own (20 KB in CGFONT.CGP) that is opened only with the switch on. As one part, every first page of notes or Working was 7 ms later with the switch off too. docs/ARCHITECTURE.md, "A line that is typed", says how to add a template.

## Item by item

| wanted | what it does now | how it was checked |
|---|---|---|
| 1 a switch | off by default, under CAS (Experimental). Turning it on says "Typed maths looks like print. × is shown as a dot." Six languages. The search has it, as "TeX Typing", first for "latex" and "tex typing", third for "tex", fifth for "dot" | v210texintest; the translations are mine and no native speaker has read them |
| 2 all alike | Calculate's typed line, history and answers; Graph&Table's functions with their y₁=; Recursion's relations with their uₙ₊₁= | pictures 1 and 5 |
| 3 the dot | in those lines, in ×10ⁿ, and in Show Working while the switch is on. Half way up with room on both sides, also in a power, so 2·5 isn't 2.5. The line itself still has × | 117 lines typed with the switch off and on: the same linear text and the same answers |
| 4 the cursor | right place and height in every template, empty boxes, selection, insert, all five shapes, glide and fade. The first figure in Graph&Table and Recursion doesn't move the rows below | the cursor walked through all 117 lines both ways: always inside its line, never two places in one; DEL gives the empty line back |
| 5 long lines, powers | they scroll as before. Figures are 18 px as Casio's, powers 12 (Casio's 11), powers in powers 11 | picture 4 |
| 6 without the letters | Casio's letters and not a word while typing; the switch says "Can't open Smooth Text. It isn't installed" | v210texintest |

What was wrong on the way and is mended: a selection inside a fraction left a black patch, answers had Casio's small ×10, Bold Maths came before this row in the search for "latex" (its words "tex" and "latex" are gone), and this row stood in the way of maths: "multiple of" and "EXP" listed it where a question had been. It has only its own words now, and a check for that.

![The templates](../shots/v210texin/2-templates.png)

[Dark](../shots/v210texin/3-templates-dark.png) · [cursor, selection, long lines](../shots/v210texin/4-cursor.png) · [apps, vectors, Show Working](../shots/v210texin/5-apps.png) · [the switch](../shots/v210texin/6-switch.png) · [Large Text](../shots/v210texin/7-large-text.png) (it doesn't change Calculate, before or now)

## With the switch off

712 screens (typing, answers, apps, menus, forms, searches, Show Working, Dark, SIM_VANILLA) are the same to the pixel as before this job. Two things do differ: System > CG100+ has one row more, so what stood under CAS (Experimental) is one lower, and the search for "typing" has Smooth Cursor sixth and no longer fifth. The test for that search presses DOWN now.

## Time and memory

From the key to the picture, in the emulator:

| | off | on |
|---|---|---|
| typing after one sum | 7 to 15 ms | 7 to 14 ms |
| the quadratic formula three times on the page | 18 to 23 | 21 to 23 |
| a line of 48 characters | 14 to 30 | 20 to 30 |
| Graph&Table, Recursion | 11 to 13 | 11 to 14 |
| the first time Calculate opens | 9 | 46: the letters are read from the file |

The limit was 50. costtest: 598 of 598. No request for memory failed with every part installed. With the switch on 32 KB less is free. With it off:

- The first page of notes or Working opens within 1 ms of what it did.
- Up to 13 KB less is free. 3 KB of it is new code and data in the core. The rest is padding: a part's variables start on a 4 KB page, and how much is lost in front of them changes with every build. Three memory lines in `v210perftest.txt` are recorded lower for it (Practise, Slope Field twice); they were 30 KB down before this job already. One key is recorded slower for it: with every part and every subject installed, in the OLED theme, Practise's answer comes after 94 ms and not 84, because a part has to be closed first.
- In a dark theme with animations, after two subjects had been opened, a form's Working then fell back to Casio's letters: it asked for 256 KB and had about 250. It asks for 240 now, and the letters take 204.

## Still weak

- A fraction in a fraction gets small at once, as TeX does it; Casio keeps its size.
- A few rare signs are Casio's own in the line: the engineering prefixes (k, M, µ), the quote sign, °F, the arrow of a conversion.
- The setting's row is in smaller letters than the others: its name is too long for theirs.

## Tests

New: `v210texintest` (654 checks, simulator) and `v210texinemutest` (21, the calculator build in the emulator: time, the same picture, memory). Changed on purpose: `v200carettest` (above), `crithomefixtest` (types "tex typing", the name without its bracket), `v200onbtest` (says why the welcome tour doesn't ask), `partstest` (two of its jobs wrote their pictures to the same files at the same time, so one could be compared with the other's; each has its own now), `onbtest` (Welcome Tour is one row further), `latetest` (four typed lines, so that the new part is used), `opt1test` (ten recorded screens of the search for "EX": one more match, so the scroll bar is a few pixels shorter; the rows are the same). Nothing was run on a real calculator.
