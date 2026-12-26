#!/usr/bin/env python3
"""V210NOTES: the subjects' notes (docs/NOTES.md, cgos/notes/). The only suite that a change to a note needs.
    tests/v210notestest.py [-v]
1. subjects  tools/notes.py check for each subject's folder: heads, boards, characters, maths, drawings, links. One check a subject, however many notes
2. example   the page with every kind of drawing: nothing wrong in it, every step differs from the one before, the answers can be covered
3. wrong     what the check has to find, one mistake at a time
4. keys      the page itself: the drawing takes the keys, a link says where it goes, Contents goes there
Prints 'passed N of M'."""
import scratch
import os
for k in [k for k in os.environ if k.startswith('SIM_') and k != 'SIM_JOBS']: del os.environ[k]          # (run.sh's: Casio's letters, the + off)
import subprocess, sys, tempfile, io
from concurrent.futures import ThreadPoolExecutor
from PIL import Image
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', 'tools'))
import notes
VERB = '-v' in sys.argv
passed = total = 0
def check(name, ok, info=''):
    global passed, total
    total += 1
    passed += bool(ok)
    if not ok or VERB: print('%-4s %s %s' % ('ok' if ok else 'FAIL', name, '' if ok else str(info)[:1500]))

class Args: board = theme = None; cover = False; no_picture = True; out = tempfile.mkdtemp()
def one(path): return notes.check(path, Args)
pool = ThreadPoolExecutor(int(os.environ.get('SIM_JOBS', '8')))
notes.names()

for s in notes.SUBJECTS:
    d = os.path.join(notes.NOTES, s)
    files = sorted(os.path.join(d, f) for f in os.listdir(d) if f.endswith('.md')) if os.path.isdir(d) else []
    out = list(pool.map(one, files))
    refs = [(b, r) for f in files for b, r in notes.Note(f).ref.items()]
    twice = {r for r in refs if refs.count(r) > 1 and not r[1].startswith('0')}
    check('1. ' + s, all(ok for _, ok in out) and not twice, '\n'.join(t for t, ok in out if not ok) + (' the same number twice: %s' % twice if twice else ''))

EX = os.path.join(notes.NOTES, 'example.md')
text, ok = one(EX)
check('2. example', ok, text)
n = notes.Note(EX)
page = os.path.join(Args.out, 'example.txt')
open(page, 'w', encoding='utf-8').write(n.text('aqa')[0])
def shot(s, **e): return notes.sim(page, 'Example', s, e).stdout
blocks = [l.split() for l in notes.sim(page, 'Example', '-1').stderr.decode().split('\n') if l.startswith('BLOCK')]
same = [(b[1], k) for b in blocks for k in range(1, int(b[7])) if shot('%s %s %d' % (b[3], b[1], k)) == shot('%s %s %d' % (b[3], b[1], k - 1))]
check('2. every step shows something', sum(int(b[7]) > 1 for b in blocks) >= 2 and not same, same)
check('2. covered', shot('0') != shot('0', SIM_NOTECOVER='1') and len(shot('0')) > 1000)

HEAD = 'ref: 1\ngroup: g\nfind: x\n\n# T\n\n'
def wrong(body, head=HEAD):
    p = os.path.join(tempfile.mkdtemp(), 'maths')
    os.mkdir(p)
    open(p + '/t.md', 'w', encoding='utf-8').write(head + body + '\n')
    t, ok = one(p + '/t.md')
    return '' if ok else t
FIG = '```fig 60\n%s\n```'
for name, body, says in (
        ('a word the drawing doesn\'t know', FIG % 'cricle 1 2 3', 'line 7: not known'), ('a sum it can\'t work out', FIG % 'dot 3*Q( 5', "can't work out"),
        ('a text outside', FIG % 'text 350 20 "far too long for this"', 'outside the drawing'), ('no such node', FIG % 'node A 9 9\nedge A B', 'no such node'),
        ('a drawing left open', '```fig 60\nline 1 1 2 2', 'without its closing'), ('maths', '$a=($', "maths can't be read"), ('wide maths', '$' + '+'.join('abcdefgh' * 6) + '$', 'wider than the page'),
        ('maths outside $', 'the mean x\u0304', 'without its bar'), ('maths in a cell', '| a | b |\n| of $x$ | c |', 'a cell that is one formula'), ('a long line of code', '```code\n' + 'x' * 45 + '\n```', 'over 39'),
        ('a character', 'one \u4e2d two', 'no character'), ('a form', '[x](form:SHMM)', 'there is "SHM"'), ('a form\'s row', '[x](form:SHM;Amplitud=1)', 'has no row'),
        ('a kind of link', '[x](web:SHM)', 'a link goes to'), ('a link in a line', 'see [x](form:SHM) now', 'line of its own'), ('a board', '@ wjec\na', 'no board'), ('bold', 'a **b c', 'odd number')):
    t = wrong(body)
    check('3. ' + name, says in t, t or 'nothing found')
check('3. nothing wrong', not wrong('All is well. $a=F/m$'), wrong('All is well. $a=F/m$'))
for good in ('[[1,2],[3,4]][[x],[y]]', 'det([[a,b],[c,d]])=ad-bc', 'bar(A·B)=bar(A)+bar(B)', 'ẍ=-ω^2x', 'x\u0304=5', 'u_(n+1)=2u_n', 'P(A|B)', "f'(x)", 'lim(h→0,f(h))', 'vec(r)=vec(a)', '(4-2cos(θ))/(5-4cos(θ))', '(1, 2)', 'A⊕B'):
    t = wrong('$%s$' % good)
    check('3. maths ' + good, not t, t)
check('3. words with bars', not wrong('|x| = 2\n|z − a| = r'))
check('3. the head', 'no ref' in wrong('a', 'group: g\n\n# T\n') and 'only ref:' in wrong('a', 'ref: 1\ngroup: g\nhello\n\n# T\n'))
p = os.path.join(tempfile.mkdtemp(), 'maths')
os.mkdir(p)
open(p + '/t.md', 'w').write('ref: aqa A1, edexcel 2.3\ngroup: g\n\n# T\n\nall\n@ edexcel\n## Only there\nfind: q\n@ all\nend\n')
t = notes.Note(p + '/t.md')
check('3. boards', t.ref == {'aqa': 'A1', 'edexcel': '2.3'} and t.text('aqa')[0] == 'all\nend\n' and t.text('edexcel')[0] == 'all\n## Only there\nend\n', (t.ref, t.text('aqa'), t.text('edexcel')))

def keys(body, k):
    f = os.path.join(tempfile.mkdtemp(), 't.txt')
    open(f, 'w', encoding='utf-8').write(body)
    r = subprocess.run([notes.SIM, *k.split()], env=dict(os.environ, SIM_APP='note', SIM_NOTE=f, SIM_FULL='1'), capture_output=True, timeout=60)
    return r.stdout, r.stderr.decode('utf-8', 'replace')
STEPS = 'Words\n```fig 60\nline 5 5 9 9\nstep 2\ncircle 50 30 9\nstep 3\nbox 80 9 20 20\n```\n[Go](form:SHM)\n## One\n' + 'text\n' * 30 + '## Two\nend\n' + 'more\n' * 30
a, b, c, d = [keys(STEPS, k)[0] for k in ('DOWN', 'DOWN RIGHT', 'DOWN RIGHT RIGHT', 'DOWN RIGHT RIGHT LEFT')]
check('4. steps by keys', a != b != c and b == d)
check('4. a link', 'LEFT form:SHM' in keys(STEPS, 'DOWN DOWN EXE')[1], keys(STEPS, 'DOWN DOWN EXE')[1])
check('4. contents', keys(STEPS, 'TOOLS EXE 2')[0] == keys(STEPS, 'TOOLS EXE DOWN EXE')[0] != keys(STEPS, 'TOOLS EXE 1')[0])
print('passed %d of %d' % (passed, total))
