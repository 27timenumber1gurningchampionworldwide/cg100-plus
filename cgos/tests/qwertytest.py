#!/usr/bin/env python3
"""Compare Search results and frames for on-screen and physical typing."""
import os
import subprocess
from pathlib import Path

sim = os.getenv("COST_SIM", str(Path(__file__).resolve().parents[1] / "sim/build/sim"))
env = {k: v for k, v in os.environ.items() if not k.startswith("SIM_")}
env.update(SIM_APP="os", SIM_SEARCHLOG="1", SIM_TEXTLOG="1")


def run(keys):
    p = subprocess.run([sim, *keys.split()], env=env, capture_output=True,
                       timeout=30, check=True)
    rows = [line for line in p.stderr.splitlines() if line.startswith(b"SEARCH ")]
    return rows[-1], p.stdout


# Browse mode hides the typing caret. Compare the result list and frame below it.
def results(pair):
    log, ppm = pair
    return log, ppm.split(b"\n", 3)[3][68*384*3:]


sin = "DOWN RIGHT OK UP LEFT LEFT LEFT LEFT OK DOWN DOWN LEFT OK"
count = 0
for start in ("HOME CATALOG ", "HOME OK SHIFT CATALOG "):
    for direct, keyboard in (
        ("MUL COS 8", sin + " EXE"),
        ("MUL COS 8", sin + " BACK"),
        ("MUL COS 8", sin + " TOOLS"),
        ("MUL COS 8 EXE", sin + " EXE EXE"),
        ("3", "OK DEL RIGHT OK EXE"),  # Q, DEL, W
        ("XTT", "DOWN OK RIGHT OK DEL BACK"),
        ("XTT DOT XTT", "DOWN OK DOT DOT XTT EXE"),
        ("4", "LEFT OK EXE"),
        ("MUL COS 8 DOWN", sin + " EXE DOWN"),
    ):
        expected = run(start + direct)
        actual = run(start + "TOOLS " + keyboard)
        assert results(expected) == results(actual), (start, keyboard, expected[0][:32], actual[0][:32])
        count += 1
    # The top two matches stay visible as focus moves across the letters.
    def preview(keys):
        _, ppm = run(start + keys)
        pixels = ppm.split(b"\n", 3)[3]
        assert len(pixels) == 384 * 216 * 3
        return pixels[68*384*3:118*384*3]

    first = preview("TOOLS DOWN RIGHT OK")
    assert first == preview("TOOLS DOWN RIGHT OK LEFT")
    assert first != preview("TOOLS " + sin)
    assert first == preview("MUL TOOLS")
    count += 3
    # Walk the keyboard vertically at every column, including the clipped edges.
    for col, letter in enumerate("qwertyuiop"):
        middle = "asdfghjkl"[min(col, 8)]
        bottom = "zxcvbnm"[max(0, min(col-1, 6))]
        walk = "UP OK DOWN OK DOWN OK DOWN OK UP OK UP OK"
        log, _ = run(start + "TOOLS " + "RIGHT " * col + walk)
        word = letter + middle + bottom * 2 + middle + letter
        assert log.startswith(("SEARCH " + word + "|").encode()), (col, log[:30])
        count += 1

    # Returning to the keyboard and back must preserve a scrolled selection.
    scrolled = start + "TOOLS DOWN RIGHT OK EXE " + "DOWN " * 7
    assert run(scrolled) == run(scrolled + "TOOLS EXE")
    count += 1
# With one match, EXE opens it without another confirmation. With no match
# the keyboard stays open, so a typo can be corrected immediately.
start = "HOME CATALOG "
one = "RPAR 9 3 SQUARE 6 SQRT XTT MUL SQUARE EXE"  # LOWERCASE
assert run(start + one) == run(start + "TOOLS " + one)
empty = start + "TOOLS OK OK OK OK"
assert run(empty) == run(empty + " EXE")
count += 2

# Compare the partial panel updates to a full redraw. Include horizontal
# wrap, a clipped column, navigation after typing, and returning from results.
def render(path, **settings):
    return subprocess.run([sim, "HOME", "CATALOG", "TOOLS", *path.split()],
                          env={**env, **settings}, capture_output=True,
                          timeout=30, check=True)


moves = "LEFT DOWN DOWN UP UP RIGHT DOWN RIGHT OK RIGHT"
for theme in ("Light", "Dark", "Ocean", "Mint", "Lavender"):
    for motion in ("0", "1"):
        opts = dict(SIM_THEME=theme, SIM_MENUANIM=motion, SIM_SELANIM=motion,
                    SIM_CARET="2" if motion == "1" else "0", SIM_ANIMLOG="1")
        for path in (moves, moves + " OK", moves + " EXE DOWN TOOLS UP LEFT"):
            fast = render(path, **opts)
            slow = render(path, SIM_SLOW="1", **opts)
            assert fast.stdout == slow.stdout, (theme, motion, path)
            assert (b"ANIM sel " in fast.stderr) == (motion == "1")
            if path == moves + " OK":
                assert (b"CARET " in fast.stderr) == (motion == "1")
            count += 1
report = render(moves, SIM_ROWCHECK="1", SIM_COST="1").stderr
assert b"ROWS MISSED" not in report
last = [l for l in report.splitlines() if l.startswith(b"COST RIGHT ")][-1]
assert int(last.split()[5]) == 2, last  # only the old and new letters
count += 1
# Keep the hint fixed and the query centred until it needs the extra room.
labels = render("MUL MUL MUL DEL DEL").stderr.splitlines()
titles = [l.split(maxsplit=3) for l in labels if l.startswith(b"TEXT ") and b" 45 " in l]
hints = [x for _, x, y, label in titles if y == b"45" and label == b"TOOLS"]
queries = [int(x) for _, x, y, label in titles if y == b"45" and label.startswith(b"Search: S")]
assert len(hints) >= 5 and len(set(hints)) == 1, hints
assert len(queries) == 5 and queries == queries[::-1] and queries[0] > queries[2], queries
count += 2
# SHIFT+OK alone is the system Redo shortcut. Move before picking a letter.
assert run("HOME CATALOG TOOLS SHIFT RIGHT OK") == run("HOME CATALOG TOOLS RIGHT OK")
count += 1
# The header names the next action, including when no matches are left.
for path, action in [("", b"Hide"), ("OK OK OK OK", b"Hide"), ("TOOLS", b"Show")]:
    frame = render(path).stderr.split(b"KEY ")[-1]
    assert b" 45 TOOLS" in frame and b" 45 " + action in frame
    assert b" 45 EXE" not in frame
    count += 1
print(f"passed {count} of {count}")
