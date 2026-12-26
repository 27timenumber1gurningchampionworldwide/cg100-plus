#!/usr/bin/env python3
"""v210work: "Why?": OK on a line of a Working says why it is allowed (cas_why.c).

Every line of every sum in v210working_table.txt has a text (or is in NONE, with the reason); the texts fit the box; and the
keys, from HOME: OK lights a line, UP and DOWN move it, OK shows the text, BACK takes the light off, EXE closes, all as it was
for who never presses OK and with the + off.    tests/v210whytest.py [-v]"""
import os, re, sys
from concurrent.futures import ThreadPoolExecutor
os.chdir(os.path.dirname(os.path.abspath(__file__)))
for k in [k for k in os.environ if k.startswith('SIM_')]: del os.environ[k]
sys.path.insert(0, '.')
from v210worklib import run, readable
from v210workingtest import table
import critcalcfixtest as K
VERB = '-v' in sys.argv
# lines that only say what is so, not what is done
NONE = [r'^[xuvyYABCUn] ?=', r'^[xuvyABCUn] ?≠', r'^x ?[<>≤≥]', r'^du/dx ?=', r'^dv/dx ?=', r'^dU', r'^dx', r'is prime$', r'^\(\d\) ', r'^Y\+']
good = total = 0
def check(name, ok, info=''):
    global good, total
    total += 1; good += bool(ok)
    if not ok or VERB: print(('ok   ' if ok else 'FAIL ') + name + ('' if ok else ': ' + str(info)))

src = open('../src/cas_why.c', encoding='latin-1').read()
texts = re.findall(r'^    \{ "((?:[^"\\]|\\.)*)", "((?:[^"\\]|\\.)*)", (?:NULL|"[^"]*") \},$', src, re.M)
length = lambda t: len(re.sub(r'\\x[0-9a-f]{2}', '.', t))
check('the table is read', len(texts) > 100, len(texts))
for l, t in texts: check('fits: ' + l, length(t) <= 122 and t.endswith('.'), length(t))

def whys(cmd):
    out = []
    for l in run([cmd], SIM_DEG='1', SIM_WORKWHY='1').split(b'\n'):
        if l.startswith(b'    | '): out.append([readable(l[6:]), ''])
        elif l.startswith(b'    ? '): out[-1][1] = readable(l[6:])
    return out
jobs = [c for c, _ in table()]
with ThreadPoolExecutor(8) as ex: got = list(ex.map(whys, jobs))
for c, rows in zip(jobs, got):
    bad = [r for r, y in rows if not y and not any(re.search(p, r) for p in NONE)]
    check('every line of ' + c, rows and not bad, bad)
    if VERB:
        for r, y in rows: print('       %-60s %s' % (r, y or '-'))

W = K.WORK
Q = K.SOLVE + '2x+3=11);' + W
last = lambda k, **kw: K.play(k, **kw)
flat = lambda t: re.sub(r'[^a-z0-9]', '', t.lower())
plain, lit, down, box, back, shut = (last(Q + k) for k in ('', '{OK}', '{OK}{DOWN}', '{OK}{DOWN}{OK}', '{OK}{BACK}', '{OK};'))
check('the hint', 'OK: Why?' in plain[1], plain[1])
check('OK lights a line', plain[3] != lit[3])
check('DOWN goes to the next', lit[3] != down[3])
check('OK says why', flat('It undoes the multiplying.') in flat(box[1]), box[1])
check('BACK takes the light off, the Working stays', back[3] == plain[3])
check('EXE closes', 'Working:' not in shut[1], shut[1])
check('BACK in the box: back to the line', last(Q + '{OK}{DOWN}{OK}{BACK}')[3] == down[3])
check('DOWN at the last line stays', last(Q + '{OK}{DOWN}{DOWN}{DOWN}')[3] == down[3])
check('UP goes back', last(Q + '{OK}{DOWN}{UP}')[3] == lit[3])
v = last(Q, vanilla=True)
check('the + off: no such words', 'Why' not in v[1], v[1])
print('%d of %d ok' % (good, total))
sys.exit(good != total)
