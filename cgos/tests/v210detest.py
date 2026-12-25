#!/usr/bin/env python3
"""V210DE: Slope Field (src/de*.c). The numbers against SciPy's (detest_expected.txt, written by detest_ref.py): curves, where and why
they stop (poles, vertical tangents, no value, stiff), equilibrium points, the methods' tables. Then the screens, by the keys a
student presses from HOME: what is written on them.
    tests/v210detest.py [-v]
Prints 'passed N of M'."""
import os, re, shutil, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
import scratch
HERE = os.path.dirname(os.path.abspath(__file__))
SRC, SIM = HERE + '/../src', HERE + '/../sim'
VERB = '-v' in sys.argv
passed = total = 0
def check(name, ok, info=''):
    global passed, total
    total += 1
    passed += bool(ok)
    if not ok or VERB: print('%-4s %s %s' % ('ok' if ok else 'FAIL', name, info if not ok or VERB else ''))

#--- the numbers
CAS = 'cas cas_alg cas_int cas_trig cas_ineq cas_sim cas_series cas_ode cas_tools'.split()
GCC = (['ccache'] if shutil.which('ccache') else []) + ['gcc', '-w', '-O1', '-g', '-DM2_HOST', '-I', SRC, '-I', SIM]
SAN = ['-fsanitize=address,undefined']
def obj(f, *flags):
    o = scratch.path(os.path.basename(f)[:-2] + '.o')
    subprocess.check_call([*GCC, *flags, '-c', f, '-o', o])
    return o
with ThreadPoolExecutor(6) as p:
    objs = list(p.map(lambda a: obj(*a), [(SRC + '/%s.c' % c,) for c in CAS] + [(SRC + '/de_num.c', *SAN), (HERE + '/detest.c', *SAN)]))
exe = scratch.path('detest')
subprocess.check_call(['gcc', *SAN, '-o', exe, *objs, '-lm'])
STOP = {'going': 0, 'end': 1, 'pole': 2, 'steep': 3, 'none': 4, 'stiff': 5, 'big': 6}
rows = [l.rstrip('\n').split('\t') for l in open(HERE + '/detest_expected.txt') if l.strip()]
r = subprocess.run([exe], input='\n'.join(x[0] for x in rows) + '\n', capture_output=True, text=True, timeout=120)
check('no fault', r.returncode == 0 and not r.stderr, r.stderr[-600:])
out = r.stdout.splitlines()
def near(a, b, tol): return len(a) == len(b) and all(abs(x - y) <= tol * (1 + abs(y)) for x, y in zip(a, b))
num = lambda s: [float(x) for x in s.split()]
for x, got in zip(rows, out + [''] * len(rows)):
    cmd = x[0].split()[0]
    if cmd == 'solve':
        g = [v.strip() for v in got.split('|')]
        h = g[0].split()
        ok = len(h) == 4 and h[0] == str(STOP[x[1].split()[0]])
        if len(x) > 2 and x[2]:
            _, at, tol = x[1].split()
            ok = ok and abs(float(h[1]) - float(at)) < 1e-5 * (1 + abs(float(at))) and int(h[2]) < 6000
            want = x[2].split('|')
            ok = ok and len(want) == len(g) - 1 and all(w != 'none' and near(num(w), num(v), float(tol)) for w, v in zip(g[1:], want))
        else: ok = ok and g[1] == 'none'
        check(x[0], ok, '%s, wanted %s' % (got, x[1:]))
    elif cmd == 'points':
        g = sorted(v.strip() for v in got.split('|')[1:])
        w = [v for v in x[1].split('|') if v] if len(x) > 1 else []
        cut = lambda v: ([round(float(q), 6) for q in v.split()[:2]], v.split(' ', 2)[2])
        check(x[0], got.split('|')[0].strip() == str(len(w)) and sorted(map(cut, g)) == sorted(map(cut, w)), '%s, wanted %s' % (got, w))
    else: check(x[0], near(num(got), num(x[1]), 1e-9), '%s, wanted %s' % (got, x[1]))
# what can't be read says which line it is in
def one(l): return subprocess.run([exe], input=l + '\n', capture_output=True, text=True).stdout.strip()
check('an error names its line', one('solve 2|x;x+*Y|0|1;1|1|1|1') == 'ERR 1 1', one('solve 2|x;x+*Y|0|1;1|1|1|1'))

print('passed %d of %d' % (passed, total))
