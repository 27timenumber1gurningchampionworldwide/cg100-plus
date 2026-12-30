#!/usr/bin/env python3
"""Exercise Find Formula through the Recursion keypad."""
import os
from pathlib import Path
import subprocess

sim = os.getenv("COST_SIM", str(Path(__file__).resolve().parents[1] / "sim/build/sim"))
env = dict(os.environ, SIM_APP="recur", SIM_TEXTLOG="1")
cases = [
    ([0.3, 0.2, 0.1, 0], "-0.1n + 0.4", "-0.1"),
    ([5, 0, 0], "0u(n-1)", "0"),
    ([0, 0, 0], "0", "0"),
    ([2, 5, 8, 11], "3n - 1", "14"),
    ([9, 6, 3, 0], "-3n + 12", "-3"),
    ([0.1, 0.2, 0.3], "0.1n", "0.4"),
    ([1, 4, 9, 16], "n^2", "25"),
    ([1, 8, 27, 64, 125], "n^3", "216"),
    ([1, 2, 4, 8], "(2)^(n-1)", "16"),
    ([2, 5, 11, 23], "2u(n-1) + 1", "47"),
    ([1, 1, 2, 3, 5], "u(n-1) + u(n-2)", "8"),
    (list(range(1, 36)), "n", "36"),
    ([1, 4, 9, 16, 26], None, None),
]
for terms, formula, next_term in cases:
    keys = ["TOOLS", "4"]
    for x in terms:
        keys.extend("DOT" if c == "." else c for c in str(x))
        keys.append("EXE")
    log = subprocess.run([sim, *keys, "EXE"], env=env, capture_output=True,
                         timeout=30, check=True).stderr.decode().split("KEY EXE")[-1]
    if formula:
        assert "u(n) = " + formula + "\n" in log, log
        assert f"Next: u({len(terms)+1}) = {next_term}\n" in log, log
    else:
        assert "No simple rule found" in log, log
# Replace a value, remove one, or extend the sequence from the result.
edits = [
    "2 EXE 4 EXE 6 NEXTTAB",
    "2 EXE 4 EXE 6 5 EXE UP OK DEL NEXTTAB",
    "2 EXE 5 EXE UP 4 EXE 6 EXE EXE",
    "2 EXE 4 EXE 9 EXE UP DEL 6 EXE DOWN EXE",
    "2 EXE 4 EXE EXE BACK 6 EXE EXE",
]
for path in edits:
    log = subprocess.run([sim, "TOOLS", "4", *path.split()], env=env, capture_output=True,
                         timeout=30, check=True).stderr.decode().split("KEY EXE")[-1]
    assert "u(n) = 2n" in log and "Next: u(4) = 8" in log, log
def screen(path):
    return subprocess.run([sim, "TOOLS", "4", *path.split()], env=env, capture_output=True,
                          timeout=30, check=True).stdout

long_list = "1 EXE 2 EXE 3 EXE 4 EXE 5 EXE 6 EXE 7 EXE "
assert screen(long_list + "PGUP PGDOWN") == screen(long_list + "DOWN")
assert screen("2 EXE 4 EXE 6 NEXTTAB PREVTAB") == screen("2 EXE 4 EXE 6 EXE")
count = len(cases) + len(edits) + 2
print(f"passed {count} of {count}")
