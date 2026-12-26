#!/usr/bin/env python3
"""V210CHECK: Check My Working (src/chk.c): does line 2 follow from line 1? Follows, Doesn't follow or Can't tell.

    tests/v210checktest.py [-v]

1. v210check_pairs.txt: pairs of lines, half of them wrong the ways students go wrong. Not one wrong verdict; how many "Can't tell"; the slip
   it names is the one that was made. (v210check_truth.py works the file's verdicts out apart from the program.)
2. lines it can't be sure about, or that mustn't get a verdict;
3. the screens, from HOME by the words a student types and from Calculate's TOOLS; nothing of it with the + off.
Keys: v200aqamathstest.py's compact ones (; EXE, _ DOWN, | UP, > RIGHT, = is =, # TOOLS, $ the next tab, ' ALPHA)."""
import os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
os.chdir(os.path.dirname(os.path.abspath(__file__)))
src = open('v200aqamathstest.py').read()
exec(src[src.index('LET = dict'):src.index('def run(')])
SIM = os.environ.get('SIM', '../sim/build/sim')
VERB = '-v' in sys.argv
passed = total = 0
def check(name, ok, info=''):
    global passed, total
    total += 1
    passed += bool(ok)
    if not ok or VERB: print('%-4s %s %s' % ('ok' if ok else 'FAIL', name, info))
def judge(rows):
    """[line 1, line 2, step, from, to, unit] each -> (verdict, slip, [what it says])"""
    text = ''.join('|'.join((r + [''] * 6)[:6][:2] + [r[2] if len(r) > 2 and r[2] else '0'] + (r + [''] * 6)[3:6]) + '\n' for r in rows)
    p = subprocess.run([SIM, '--check'], input=text.encode(), capture_output=True, timeout=300)
    out = []
    for l in p.stdout.decode('latin-1').split('\n')[:-1]:
        head, *said = l.split('|')
        v, s = head.split()
        out.append((int(v), int(s), [s_.encode('latin-1') for s_ in said]))
    return out
SLIPS = ['', 'lost', 'pm', 'noc', 'sign', 'flip', 'added', 'round']

# 1. the pairs
want = [l.rstrip('\n').split('|') for l in open('v210check_pairs.txt') if l.strip() and l[0] != '#']
got = judge([w[1:7] for w in want])
check('every pair has a verdict', len(got) == len(want) and len(want) >= 400, f'{len(got)} of {len(want)}')
nwrong = cant = misnamed = 0
for w, (v, s, said) in zip(want, got):
    text = '|'.join(w[1:]), v, SLIPS[s], said
    if v == 2: cant += 1; print("CAN'T TELL", *text); continue
    if (v == 1) != (w[0] == 'N') or (w[0] == 'A') != (SLIPS[s] == 'added'): nwrong += 1; print('WRONG', *text)
    if w[0] == 'N' and (w[7] if len(w) > 7 else '') != SLIPS[s]: misnamed += 1; print('SLIP', *text)
print(f"{len(want)} pairs, {sum(w[0] == 'N' for w in want)} of them wrong: {nwrong} wrong verdicts, {cant} times Can't tell, {misnamed} slips misnamed")
check('no wrong verdict', nwrong == 0)
check("Can't tell: none of these", cant == 0)
check('the slip is the one that was made', misnamed == 0)

# 2. (lines, the verdict, what it says)
CASES = [
    (['x^2=-6', 'x^2=-7'], 2, b"Neither line has a real solution"),
    (['sin(x)=((1)/(2))', 'x=30,x=150', '', '', '', 'deg'], 0, b'Same solutions from 0 to 360'),
    (['sin(x)=((1)/(2))', 'x=30', '', '', '', 'deg'], 2, b"Give the question's range"),
    (['x+1', 'x=2'], 2, b'Line 1 is an expression'),
    (['x+', 'x'], 2, b"Line 1 can't be read here"),
    (['Ans+1', 'x'], 2, b"Line 1 can't be read here"),
    (['x=3', 'x=x'], 0, b'always true'),
    (['x=x', 'x=3'], 1, b"Line 1 is always true, line 2 isn't"),
    (['ln(x^2)', '2ln(x)'], 0, b'The same wherever line 2 has a value'),
    (['e^x+1=1', 'x=0'], 1, b"x=0 doesn't fit line 1"),
    (['x^2=5x', 'x=5'], 1, b'Divided by x, but x can be 0'),
    (['(x-2)(x+1)=3(x-2)', 'x+1=3'], 0, b'Same solutions'),
    (['(x-2)(x+1)=4(x-2)', 'x+1=4'], 1, b'Divided by x\x872, but x\x872 can be 0'),
    (['3x^2', 'x^3', '2'], 1, b'No +c'),
    (['3x^2', 'x^3+C', '2'], 0, b'Line 2 differentiated is line 1'),
    (['x^2', '2x', '1'], 0, b'It is the derivative for every x'),
    (['integrate(x,x)', 'x', '1'], 2, b'Line 1 is an integral already'),
    (['x^2+8x+10', '=(x+4)^2-6'], 0, b'The same for every x'),
    (['Y=x^2+1', '=x^2+2'], 1, b'At x=2'),
    (['x=1,x=2,x=3,x=4,x=5,x=6,x=7,x=8,x=9,x=10,x=11,x=12,x=13,x=14,x=15,x=16,x=17,x=18', 'x=1'], 2, b"can't be read here"),
    (['x^40-1=0', 'x=1,x=-1'], 0, b'Same solutions'),
    (['x^2>4x', '3x>12'], 1, b'fits only line 1'),
    (['V=IR', 'I=((V)/(R))'], None, b''),            # (i is the imaginary unit: whatever it says, it says something)
    (['(' * 90 + 'x' + ')' * 90, 'x'], 2, b"can't be read here"),
    (['x' * 400, 'x'], 2, b''),
]
for (r, v, says), (gv, gs, said) in zip(CASES, judge([c[0] for c in CASES])):
    check('%s -> %s' % (r[0][:40], r[1][:40]), (v is None or gv == v) and says in b'|'.join(said), (gv, said))

# 3. the screens
def run(k, vanilla=False):
    e = {a: b for a, b in os.environ.items() if not a.startswith('SIM_')}
    e.update(SIM_APP='os', SIM_TEXTLOG='1', SIM_MATHLOG='1', SIM_FIELDLOG='1', SIM_SLOW='1')
    if vanilla: e['SIM_VANILLA'] = '1'
    p = subprocess.run([SIM] + keys(k.replace('.', '{DOT}')).split(), capture_output=True, timeout=240, env=e)
    part = re.split(r'\n(?=KEY )', p.stderr.decode('latin-1'))[-1]
    return p.returncode, ' | '.join(decode(m) for m in re.findall(r'^(?:TEXT|MATH|FIELD) -?\d+ -?\d+ (.*)$', part, re.M))
flat = lambda s: re.sub(r'\s+', '', s)
OPEN = '{CATALOG}"CHECK MY WORKING";'
UP4 = '#||||'                                # Calculate's TOOLS, from the bottom: Help, Show That, R Form, this
SCREENS = [
    ('the form', OPEN, ['Check My Working', 'Line 1:', 'Line 2:', 'Line 2 is:', 'The next line'], ['From=']),
    ('a lost root', OPEN + 'x²=5x;x=5;$', ["Doesn't follow", 'x=0 is lost: it fits only line 1', 'Divided by x, but x can be 0'], []),
    ('a forgotten minus', OPEN + 'x²=9;x=3;$', ["Doesn't follow", 'x=-3 is lost', 'Both signs are needed'], []),
    ('it follows', OPEN + 'x²=5x;x²-5x=0;$', ['Follows', 'Same solutions'], ["Doesn't"]),
    ('two expressions', OPEN + '(x+3)²;x²+9;$', ["Doesn't follow", 'At x=2 line 1 gives 25', 'and line 2 gives 13'], []),
    ('squaring', OPEN + 'x-2=1;(x-2)²=1;$', ['Follows', 'x=1 is added: it fits only line 2', 'Try each answer in line 1 at the end'], []),
    ('a derivative', OPEN + 'x²;2x;>_;$', ['Follows', 'It is the derivative for every x'], []),
    ('an integral with no +c', OPEN + '2x;x²;>__;$', ["Doesn't follow", 'No +c'], []),
    ('sin: the range has rows', OPEN + 'sx)=0.5;x=30;', ['Range in the question', 'From=', 'To='], []),
    ('sin: without the range', OPEN + 'sx)=0.5;x=30;$', ["Can't tell", "Give the question's range"], []),
    ('sin: with it', OPEN + 'sx)=0.5;x=30;;0;360;$', ["Doesn't follow", 'x=150° is lost'], []),
    ('an inequality', OPEN + "3-x{CATALOG UP EXE UP EXE DOWN DOWN DOWN DOWN DOWN EXE}1;x{CATALOG UP EXE UP EXE DOWN DOWN DOWN DOWN DOWN EXE}2;$", ["Doesn't follow", 'Turn the sign round'], []),
    ('letters found, as Identity Check did', OPEN + "x²+8x+10;(x+'A)²+'B;$", ['An identity when', 'a=4', 'b=-6'], ["Doesn't"]),
    ('nothing typed', OPEN + '$', ['Missing Value'], []),
    ('TOOLS has it', '1' + UP4, ['Check My Working', 'Show That', 'R Form'], []),
    ('TOOLS: the last two lines are in it', '1x²=5x;x=5' + UP4 + ';', ['Line 1:', 'x²=5x', 'x=5'], ['?']),
    ('TOOLS: and one EXE checks them', '1x²=5x;x=5' + UP4 + ';;', ["Doesn't follow", 'x=0 is lost'], []),
    ('TOOLS: both calculated', '1x²=5x;x=5;' + UP4 + ';;', ["Doesn't follow", 'x=0 is lost'], []),
    ('TOOLS: one line: the other is to type', '1(x+3)²' + UP4 + ';', ['(x+3)²', '?'], []),
    ('TOOLS: a sum and an equation are no two lines', '12x+1;x=5' + UP4 + ';', ['x=5', '?'], ['2x+1']),
]
for q in ('check my working', 'check working', 'does this follow', 'identity check', 'where is my mistake', 'verify', 'is my working correct'):
    SCREENS.append(('words: ' + q, '{CATALOG}"%s"' % q.upper(), ['Check My Working'], []))
with ThreadPoolExecutor(8) as ex: res = list(ex.map(lambda s: run(s[1]), SCREENS))
for (name, k, has, hasnt), (rc, t) in zip(SCREENS, res):
    f = flat(t)
    check(name, rc == 0 and all(flat(h) in f for h in has) and not any(flat(h) in f for h in hasnt), (rc, t[-400:]))
rc, t = run('1x²#', vanilla=True)
check('+ off: not in TOOLS', rc == 0 and 'Check' not in t, t[-200:])
print('v210checktest: %d/%d' % (passed, total))
sys.exit(passed != total)
