#!/usr/bin/env python3
"""v210formstest: every form of every engine through src/formio.h (docs/FORMS.md), REPORT-v210forms.md.
    tests/v210formstest.py [-v] [--only sci,...] [--sim PATH]
A form filled in through the interface has to give what the same values typed on its screen give: the same answers, the same lines of
Working, the same words when it refuses. sci: every case of the subjects' tests (sci_*_cases.py), and what each of them does with a 0, a
value missing and an impossible one, typed key by key from HOME (sciplay.py) and through the interface.
Prints 'passed N of M'."""
import glob, importlib, os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
A = sys.argv[1:]
V = '-v' in A
if '--sim' in A: os.environ['COST_SIM'] = os.path.abspath(A[A.index('--sim') + 1])
import scratch, sciplay
from sciplay import plain
SIM = sciplay.SIM
ONLY = A[A.index('--only') + 1].split(',') if '--only' in A else None
JOBS = int(os.environ.get('SIM_JOBS', '4'))
passed = total = 0
def check(name, ok, why=''):
    global passed, total
    total += 1
    passed += bool(ok)
    if V or not ok: print(('%s %s %s' % ('ok  ' if ok else 'FAIL', name, '' if ok else why))[:900])

esc = lambda s: s.replace('\n', '\\n').replace('\t', '\\t')
def forms(script, **env):
    """the lines that sim/forms.inc prints for a script (a list of tuples)"""
    e = {k: v for k, v in os.environ.items() if not k.startswith('SIM_')}
    e.update(SIM_APP='forms', **env)
    text = '\n'.join('\t'.join(esc(str(w)) for w in l) for l in script) + '\n'
    p = subprocess.run([SIM], input=text.encode('latin-1'), capture_output=True, timeout=600, env=e, cwd=scratch.DIR)
    out = p.stderr.decode('latin-1').split('\n')
    if p.returncode: out.append('EXIT\t%d' % p.returncode)
    return out
def results(lines):
    """name of each question ('echo' lines "@name"): dict(ans, lines, err, set: what was refused)"""
    res, r = {}, None
    for l in lines:
        t = l.split('\t')
        if l.startswith('@'): r = res[l[1:]] = dict(ans=[], lines=[], err='', refused=[], fields=[], solved=None, log=[])
        elif r is None: continue
        elif t[0] == 'ANS': r['ans'].append(t[2:])
        elif t[0] == 'LINE': r['lines'].append((int(t[2]), t[3]))
        elif t[0] == 'FIELD': r['fields'].append(t[1:])
        elif t[0] == 'SOLVE': r['solved'] = t[1] == '1'
        elif t[0] == 'ERR':
            if t[5] == 'solve': r['err'] = ' '.join(x for x in t[1:4] if x)
            else: r['refused'].append((t[5], ' '.join(x for x in t[1:4] if x)))
        elif t[0] == 'EXIT': r['err'] = l
        else: r['log'].append(l)
    return res
def bare(s):
    """a line without what the two logs write differently: brackets, fraction bars, raised marks, spaces"""
    return re.sub(r'[{}()^/\xb9\xbb\s]|sqrt|\x86', '', plain(s))

# ---------------------------------------------------------------- the subjects' forms (sci.c)
def ascii_of(v):
    """sciplay's expression() as formio's text"""
    v = re.sub(r'sin\(|cos\(|tan\(|(?<=\d)e(?=-?\d)|[a-wyz]', lambda m: m.group(0) if len(m.group(0)) > 1 or re.match(r'\de-?\d', v[max(m.start() - 1, 0):]) else m.group(0).upper(), v)     # (a letter is ALPHA's capital)
    v = re.sub(r'#(\d)\{', r'root(\1,{', v)
    out, i, ends = '', 0, []
    while i < len(v):
        c = v[i]
        if v.startswith('#{', i): out += 'sqrt('; ends.append(')'); i += 2; continue
        if v.startswith('^{', i): out += '^('; ends.append(')'); i += 2; continue
        if v.startswith(',{', i) and out.rfind('root(') >= 0: out += ','; ends.append(')'); i += 2; continue
        if c == '{': out += '('; ends.append(')')
        elif c == '}': out += ends.pop()
        elif c == '^': out += '^(' + v[i + 1] + ')'; i += 1
        else: out += {'\u03c0': 'pi', '\u2264': '<=', '\u2265': '>='}.get(c, c)
        i += 1
    return re.sub(r'(?<=\d)e(?=-?\d)', 'E', out)
def number_of(v): return re.sub(r'(?<=[\d.])e\+?(?=-?\d)', 'E', v).replace('/', '\xb9').replace('\u03c0', 'pi')

def sci_script(n, f, values, grid, acc, how=0):
    """the calls for one of scitest's cases, its fields found as sciplay.play finds them"""
    s = [('open', 0, n, how)]
    base = 1 if f['grid'] else 0
    opt, let = [int(x['d']) for x in f['f']], []
    at = lambda i: base + sum(not x['flags'] & sciplay.HIDE for x in f['f'][:i])
    G = f['grid']
    if G and G['more'] and any(v == f['f'][0]['opts'][1] or f['f'][0]['opts'][1].startswith(v) for _, v in values): s.append(('set', at(0), '#1')); opt[0] = 1
    if grid is not None and G:
        side, now, rows = 'R', 0, []
        for row in grid:
            row = list(row)
            if 's' in G['kind']:
                if row[0] != side: now ^= 1
                side = row[0]
                row[0] = '#%d' % now
            rows.append('\t'.join(c if c[:1] == '#' or G['kind'][i] in 'ftv' else number_of(c) for i, c in enumerate(row)))
        s.append(('set', 0, '\n'.join(rows)))
    show = lambda: [i for i, x in enumerate(f['f']) if not x['flags'] & sciplay.HIDE and (x['when'] < 0 or x['on'] >> opt[x['when']] & 1) and (not x['flags'] & sciplay.LETTER or x['on'] < len(let))]
    called = lambda i: f['f'][i]['name'].replace('%c', let[f['f'][i]['on']]) if f['f'][i]['flags'] & sciplay.LETTER else f['f'][i]['name']
    for name, v in values:
        c = [i for i in show() if called(i) == name] or [i for i in show() if called(i).startswith(name)]
        i, x = c[0], f['f'][c[0]]
        if x['opts']:
            o = ([q for q, t in enumerate(x['opts']) if t.startswith(v[1:])] or [int(v[1:]) - 1]) if v[0] == '#' else [q for q, t in enumerate(x['opts']) if t == v] or [q for q, t in enumerate(x['opts']) if t.startswith(v)]
            s.append(('set', at(i), '#%d' % o[0]))
            opt[i] = o[0]
            continue
        if x['flags'] & (sciplay.EXPR | sciplay.ALG):
            if v: s.append(('set', at(i), ascii_of(v)))
            if x['flags'] & sciplay.EXPR: let = sciplay.letters(v)
            continue
        v, _, u = v.partition(' ')
        if u and len(x['units']) > 1: s.append(('unit', at(i), x['units_raw'][x['units'].index(u)]))
        if v == '?': continue
        s.append(('set', at(i), number_of(v) if re.match(r'[-+.\d(]', v) and not (x['flags'] & sciplay.MR and v[0] == '(') else v))
    if acc: s.append(('set', base + sum(not x['flags'] & sciplay.HIDE for x in f['f']), '#%d' % acc))
    return s

def sci():
    F = list(sciplay.load().values())
    log = sciplay.sim(sciplay.HOME['Chemistry'], SIM_SCIDUMP='1')[1]        # (the units as the calculator has them)
    raw = [[u for u in l.split('\t')[8].split('|')] for l in log.split('\n') if l.startswith('SCIF\t')]
    for f in F:
        for x in f['f']: x['units_raw'] = raw.pop(0)
    names = {int(t[2]): plain(t[3]) for t in (l.split('\t') for l in forms([('list', 0)])) if t[0] == 'FORM'}
    check('sci: every form is listed, by its name', names == {n: f['name'] for n, f in enumerate(F) if not f['page']}, set(names.values()) ^ {f['name'] for f in F if not f['page']})
    number = {(f['subject'], f['name']): n for n, f in enumerate(F)}
    split = lambda s: [tuple(x.strip().split('=', 1)) for x in s.split(';') if x.strip()]
    jobs = []
    for p in sorted(glob.glob(HERE + '/sci_*_cases.py')):
        m = importlib.import_module(os.path.basename(p)[:-3])
        for form, vals, want, more in (c[:4] for c in m.CASES):
            n, t = number[(m.SUBJECT, form)], more.get('table')
            jobs.append((n, vals, t, more.get('acc', 0)))
            if 'unit' in more: jobs.append((n, more['unit'], t, 0))
            for kind in ('zero', 'miss', 'bad'):
                k = more.get(kind)
                if k is None: continue
                if isinstance(k, list): jobs.append((n, vals, k, 0))
                elif '=' in k or k == '': jobs.append((n, k, t, 0))
                else: jobs.append((n, '; '.join('%s=0' % a if a == k else '%s=%s' % (a, b) for a, b in split(vals)), t, 0))
    jobs = [j for j in jobs if not j[2] or any(c for r in j[2] for c in r)]          # (an empty table: play() counts a row that isn't there)
    done = {n for n, *_ in jobs}
    for n in names: check('sci: %s is tried' % names[n], n in done)
    script = {'0': [], '2': []}
    for q, (n, vals, t, acc) in enumerate(jobs):
        gcse = F[n]['subject'] == 'GCSE Maths'
        script['2' if gcse else '0'] += [('echo', '@%d' % q)] + sci_script(n, F[n], split(vals), t, acc) + [('solve',), ('dump',), ('close',)]
    got = {}
    for b, s in script.items(): got.update(results(forms(s, SIM_BOARD=b)))
    def typed(j):
        n, vals, t, acc = j
        return sciplay.play(F[n]['name'], split(vals), t, acc, subject=F[n]['subject'])
    with ThreadPoolExecutor(JOBS) as ex:
        for q, (j, (ans, work, err, _)) in enumerate(zip(jobs, ex.map(typed, jobs))):
            g = got.get(str(q)) or dict(ans=[], lines=[], err='no result', refused=[])
            tag = 'sci %s: %s %s' % (F[j[0]]['name'], j[1], j[2] or '')
            mine = {plain(a[0]): bare(a[1] + a[2]) for a in g['ans']}
            grey = work[len(g['lines']):]           # (beside an answer: its value before rounding, which play() finds as drawn)
            check(tag, mine == {a: bare(v) for a, v in ans.items()} and [bare(l) for _, l in g['lines']] == [bare(w) for w in work[:len(g['lines'])]] and all(re.fullmatch(r'\(-?\d.*\)|\(.*\)', w) for w in grey)
                  and bare(g['err']) == ('' if ans else bare(err)), '-> %s, on the screen %s' % (g, (ans, work, err)))

for name, f in (('sci', sci),):
    if not ONLY or name in ONLY: f()
print('passed %d of %d' % (passed, total))
sys.exit(passed != total)
