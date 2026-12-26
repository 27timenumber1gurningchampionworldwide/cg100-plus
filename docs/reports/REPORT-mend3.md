# REPORT mend3: v200smoothtest on main

**The suite passes on today's main (`af5cbab78`): 374 of 374. No code and no test is changed here, only which changes ask for the suite.**
That commit also has a full pass of all suites (26 December, 19:53).

- **What failed:** the full run on `d3ff4dae7` (26 December, 01:08), with 272 of 354.
- **Why:** the landing `4fd73b9ca` (critgraphfix) made CG100+ show a message when a graph has nothing in the window. The test draws such a graph (y = 1E5) to get
  the page without a curve, and compares every other picture with it. The message was in that picture, so 82 checks failed. The graphs themselves were right.
- **Mended already:** `8dffb9ead` (v200eqfast, landed as `121657633`) closes the message with BACK before the picture is taken. No check was taken out.
- **Why the landing wasn't stopped:** critgraphfix changed `gt_graph.c` and other `gt_` files, and `groups.txt` asked for this suite only after changes to the line drawer, the 3D drawer
  and the themes. It now asks for it after a change to any `cgos/src/gt_*.c` too (about 60 CPU seconds).

Nothing here has run on a real calculator, and nothing on the calculator changes.
