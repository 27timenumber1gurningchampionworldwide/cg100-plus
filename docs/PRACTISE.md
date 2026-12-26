# Practise

TOOLS in a form, or PRACTISE in HOME's search: a question with new numbers, an answer typed in, a verdict (Right, Nearly, Not Yet), the Working, the next one.
It is a part of its own, `CGPRACT.CGP` (`src/practise.c`). The form works out the answer and writes the Working (docs/FORMS.md): no answer is kept in Practise.

## A question on a science form

One line in `src/practise_sci.inc`: the form's name, then its ways to ask with `|` between them, the easy ones first.

    { "Kinetic Energy", "m=[900..1500:100];v=[8..30];?E|m=[900..1500:100];E~1=[100..400:50];?v" },

- `m=[900..1500:100]`: the field whose letter in the form's equations is `m`: 900 to 1500 in steps of 100. `[2,5,7]` one of these; `[&2,5,7]` the
  one at the same place as the last pick; `{@1*2}` worked out of the first draw; `<[2..9]>` at the start draws a number for that and shows nothing.
- `E~1=`: in the field's unit number 1 (the order of its list, from 0). `X=#1` a choice, shown; `X.=#1` not shown. `g` alone: the value the field starts with.
- `?v` find that field, `?v~1` in that unit, `?'Name'` find the answer with that name.
- `*` at the end: the answer takes a constant that the question doesn't show (the speed of light), or counts animals: 0.5 % away is right too.

Choose numbers as in a textbook: a car has 900 kg or more, a resistor's answer isn't 13.0769 if it can be 13. Then:

1. a formula for it in `cgos/tests/v210pract_sci.py`, from the textbook and not from the form;
2. `cgos/tests/run.sh v210practest`;
3. read what it asks: `SIM_APP=practise SIM_SEEDS=5 cgos/sim/build/sim`.

## The verdict

`practise_judge()` compares values, so any way of writing the number is right: 3000, 3E3, 1200×2.5.

- **Right**: equal, or the answer rounded to 2 figures or more.
- **Nearly**: 1 figure, a rounded number where all of it is asked for, a power of ten or 60, 3600, 3.6 or 273 away (units), less than 2 % away.
- **Not Yet**: the rest. It never tells the answer; Working does.
