#!/usr/bin/env python3
"""V103PERF: what makes the screens quick stays quick, and gives what it gave (REPORT-v103perf.md).

blit   the status bars' and icons' drawing (blit.c, only in the calculator's build) puts the pixels a plain loop puts
num    a number's text (eval.c ev_num_text) is the text the plain way gives, for millions of numbers
value  a formula at a point (eval.c ec_quick, plain doubles) is the evaluator's own value to the last bit, or its own error
emu    the main screens in the emulated calculator: ms from a key to the finished picture, ms of work after it, and the pace of a
       held key, against v103perftest.txt: over a tenth worse fails (needs the private emulator)

    tests/v103perftest.py [part ...] [-v]        tests/v103perftest.py --update   (the times from this build)"""
import os, re, subprocess, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
os.chdir(HERE)
SIM = os.path.join(HERE, '../sim/build/sim')
V = '-v' in sys.argv
PARTS = [a for a in sys.argv[1:] if a[0] != '-'] or ['blit', 'num', 'value', 'emu']
passed = total = 0


def check(name, ok, why=''):
    global passed, total
    total += 1
    passed += bool(ok)
    if V or not ok: print('%s %s%s' % ('ok  ' if ok else 'FAIL', name, '' if ok and not V else ': %s' % (why,)))


def compiled(src, *more):
    """the C program, built and run: (exit code, what it said)"""
    with tempfile.TemporaryDirectory() as t:
        if 'num' in src:
            s = open('../src/eval.c', encoding='latin1').read()
            a, b = s.index('#define P10 '), s.index('/* GT4: a value worked out inside the line')
            open(t + '/num_new.inc', 'w', encoding='latin1').write(s[a:b])
        p = subprocess.run(['gcc', '-O1', '-w', '-fsanitize=undefined', '-DM2_HOST', '-I', t, '-o', t + '/a', src, *more, '-lm'], capture_output=True, text=True)
        if p.returncode: return p.returncode, p.stderr[-600:]
        p = subprocess.run([t + '/a'], capture_output=True, text=True)
        return p.returncode, p.stdout + p.stderr


if 'blit' in PARTS:
    r, o = compiled('v103perf_blit.c', '../src/blit.c')
    check('blit: 60,000 pictures as pixel by pixel', r == 0 and ' 0 wrong' in o and 'runtime' not in o, o)
if 'num' in PARTS:
    r, o = compiled('v103perf_num.c')
    check('num: 3,000,000 numbers as the plain way writes them', r == 0 and ' 0 wrong' in o and 'runtime' not in o, o)
if 'value' in PARTS:
    EXTRA = '''x^2-3 sin(x) 2x+1 x^3-4x (x)^2/4 e^x ln(x) log10(x) abs(x-1) root(3,x) x^(1/3) x^(-1) x^A A^x A/x x/A 2^x (-8)^x x^x sqrt(x)
sqrt(A)+pi pi/3+x 1/3+1/6 sin(pi/6)+x tan(x) cos(2x) asin(x) sinh(x) logab(2,x) (x)-(x) -x^2 x*0 0*x 0/x x/0 1/(x-1) 1/(pi-pi) x^0 0^x
(1/3)^x sqrt(2)*sqrt(8) sqrt(2)x (1+sqrt(2))/(x) 10^(x) 10^(10^x) Int(x) Frac(x) Intg(x) Rnd(x) RndFix(x,2) GCD(x,3) sec(x) cot(x)
mixed(1,2,x) cube(x) 3.5x .5x+A theta+x ln(A) sqrt(A)*x A-A A^2+x^2 sin(A)*x tan(A) abs(A)*x'''.split()
    env = {k: v for k, v in os.environ.items() if not k.startswith('SIM_')}
    env['SIM_APP'] = 'os'
    lines = [l for l in open('opt1_exprs.txt', encoding='latin1').read().split('\n') if l] + EXTRA
    text = ('\n'.join(lines) + '\n').encode('latin1')
    a, b = [subprocess.run([SIM, '--value', 'all'], input=text, env=dict(env, **e), capture_output=True).stdout.split(b'\n') for e in ({}, {'SIM_NOEVCACHE': '1'})]
    bad = [(lines[i // 320], a[i], b[i]) for i in range(min(len(a), len(b))) if a[i] != b[i]]
    check('value: %d lines at 40 points in 8 settings, to the last bit' % len(lines), len(a) == len(b) > 320 * len(lines) and not bad, (len(a), len(b), len(bad), bad[:3]))
if 'emu' in PARTS:
    import v103perfemu
    for name, ok, why in v103perfemu.compare('--update' in sys.argv): check(name, ok, why)
print('v103perftest: passed %d of %d' % (passed, total))
sys.exit(passed != total)
