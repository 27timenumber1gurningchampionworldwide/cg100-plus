/* V210PRACT: Practise: a question with new numbers, an answer typed, a verdict, the Working, the next one. A part: CGPRACT.CGP.

   Where it is: TOOLS of each form that has questions, and one row in HOME's search ("practise"), which opens the page of all of them.

   A question is a line of data in practise_*.inc (their own file says how it is written) and a form (formio.h) that works it out, so an answer
   here and its Working are the form's own. HOW TO ADD ONE: a line there; tests/v210practest.py then wants its answer from a formula of its own. */
#ifndef PRACTISE_H
#define PRACTISE_H
#include <stdbool.h>
#include <stdint.h>

bool practise_has(int id);          /* there are questions for this form (FIO_ID) */
bool practise_form(int id);         /* its questions, the easy ones first; true: HOME was pressed */
bool practise_page(void);           /* all of them; true: HOME */

/* The judge, by itself for the tests. v: the answer; n: the figures that are asked for; kind: no rounding is right (EXACT), it has a unit, it
   is a temperature, 0.5 % away is right too (LOOSE). why: what is said beside the verdict, "" nothing */
enum { PR_EXACT = 1, PR_UNIT = 2, PR_TEMP = 4, PR_LOOSE = 8 };
typedef enum { PR_RIGHT, PR_NEARLY, PR_NOT_YET } pr_verdict_t;
pr_verdict_t practise_judge(double x, double v, int n, int kind, char *why, int size);
#ifdef M2_HOST
void practise_dump(int seeds);          /* 0: judge the lines of stdin: x v n kind */
#endif
#endif
