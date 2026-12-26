#!/usr/bin/env python3
"""The subjects' notes (docs/NOTES.md): checks them, makes pictures of them, and packs them for the calculator.

    cgos/tools/notes.py check FILE.md ...           what is wrong in them, and a picture of every screen of each
    cgos/tools/notes.py check cgos/notes/physics    a whole folder
         --board edexcel   as that board's students see it (without: every board the note has, one after the other)
         --theme OLED      the picture in that theme
         --cover           the picture with the answers covered
         --no-picture      only the check
         --out DIR         where the pictures go (without: cgos/notes/build/)

Needs the simulator: cgos/sim/build.sh first. Ends with 1 when something is wrong; a WARNING is only worth a look.
"""
import argparse, os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))
CGOS = os.path.dirname(HERE)
NOTES = os.path.join(CGOS, 'notes')
SIM = os.environ.get('CG_SIM') or os.path.join(CGOS, 'sim', 'build', 'sim')
BOARDS = ['aqa', 'edexcel', 'ocr', 'mei']
# a subject's folder (its key in src/subject.c) and the boards it has
SUBJECTS = {'maths': ['aqa', 'edexcel'], 'further': ['aqa', 'edexcel', 'ocr', 'mei'], 'biology': ['aqa'], 'chemistry': ['aqa'],
            'physics': ['aqa'], 'computing': ['aqa'], 'gcse': ['aqa', 'edexcel']}
KINDS = ('note', 'form', 'solve', 'practise', 'show', 'search')


class Note:
    def __init__(self, path):
        self.path, self.wrong, self.warn = path, [], []
        self.subject = os.path.basename(os.path.dirname(os.path.abspath(path)))
        self.head = {'ref': [], 'group': [], 'boards': [], 'option': [], 'find': []}
        self.title, self.lines = '', []
        text = open(path, encoding='utf-8').read().replace('\r', '')
        rows = text.split('\n')
        i = 0
        while i < len(rows) and not rows[i].startswith('# '):
            m = re.match(r'([a-z]+):\s*(.*?)\s*$', rows[i])
            if m and m[1] in self.head:
                self.head[m[1]].append(m[2])
            elif rows[i].strip():
                self.bad(i, 'before the title only ref:, group:, boards:, option: and find: lines')
            i += 1
        if i == len(rows):
            self.wrong.append('no "# Title" line')
            return
        self.title = rows[i][2:].strip()
        self.first = i + 1
        self.lines = rows[i + 1:]
        while self.lines and not self.lines[-1].strip():
            self.lines.pop()
        has = SUBJECTS.get(self.subject, BOARDS)
        self.boards = (' '.join(self.head['boards'])).replace(',', ' ').split() or has
        for b in self.boards:
            if b not in has:
                self.wrong.append('boards: %s has no board "%s"' % (self.subject, b))
        self.boards = [b for b in self.boards if b in has] or has
        self.ref = self.by_board('ref')
        self.group = self.by_board('group')

    def bad(self, i, what):
        self.wrong.append('line %d: %s' % (i + 1, what))

    def by_board(self, key):
        """'3.6.1.3' for everybody, or 'aqa 3.6.1.3, edexcel 5.1': {board: value}"""
        out = {}
        for part in (p.strip() for row in self.head[key] for p in (row.split(','))):
            w = part.split(' ', 1)
            if w[0] in BOARDS and len(w) > 1:
                out[w[0]] = w[1].strip()
            elif part:
                for b in self.boards:
                    out.setdefault(b, part)
        if key != 'option':
            for b in self.boards:
                if b not in out:
                    self.wrong.append('no %s: for %s' % (key, b))
        return out

    def text(self, board):
        """what the calculator shows a student of that board; and each byte's line in the file"""
        out, at, on, fig = [], [], True, False
        for i, r in enumerate(self.lines):
            if r.startswith('```'):
                fig = not fig
            if not fig and r.startswith('@ '):
                w = r[2:].replace(',', ' ').split()
                on = 'all' in w or board in w
                for x in w:
                    if x != 'all' and x not in BOARDS:
                        self.bad(self.first + i, 'no board "%s"' % x)
                continue
            if not fig and r.startswith('find:'):
                continue
            if on:
                out.append(r)
                at.append(self.first + i)
        while out and not out[0].strip():
            out.pop(0), at.pop(0)
        return '\n'.join(out) + '\n', at

    def finds(self):
        """[(heading or '', words)]"""
        out, h = [('', ' '.join(self.head['find']))], ''
        for r in self.lines:
            if r.startswith('## '):
                h = r[3:].strip()
            elif r.startswith('find:'):
                out.append((h, r[5:].strip()))
        return out

    def headings(self):
        return [r[3:].strip() for r in self.lines if r.startswith('## ')]


def sim(text_path, title, shot, more=None):
    env = {k: v for k, v in os.environ.items() if not k.startswith('SIM_')}       # (tests/run.sh sets some for the other suites)
    env.update(SIM_APP='note', SIM_NOTE=text_path, SIM_NOTETITLE=title, SIM_NOTESHOT=shot)
    env['SIM_FULL'] = '1'                   # the whole panel, as the calculator shows CG100+
    env.update(more or {})
    return subprocess.run([SIM], env=env, capture_output=True, timeout=60)


_names = None


def names():
    global _names
    if _names is None:
        r = subprocess.run([SIM], env=dict(os.environ, SIM_APP='note', SIM_NOTE='-names'), capture_output=True, timeout=60)
        _names = {'form': {}, 'solve': {}}
        sys.path.insert(0, HERE)
        import langpack
        for l in r.stdout.split(b'\n'):        # (the calculator's own signs as people type them)
            l = '\t'.join(langpack.readable(x) for x in l.split(b'\t'))
            k, _, n = l.partition(' ')
            if k in _names:
                n, *rows = n.split('\t')
                _names[k].setdefault(n, []).extend(rows)
    return _names


def all_notes(subject):
    d = os.path.join(NOTES, subject)
    return [Note(os.path.join(d, f)) for f in sorted(os.listdir(d)) if f.endswith('.md')] if os.path.isdir(d) else []


_peers = {}


def link_wrong(note, target):
    """what is wrong with a link's target, or None"""
    kind, _, what = target.partition(':')
    if kind not in KINDS or not what:
        return 'a link goes to %s' % ', '.join(k + ':' for k in KINDS)
    what = what.split(';')[0].strip()
    if kind == 'search' and len(what.split()) > 6:
        return 'search: up to 6 words'
    if kind in ('form', 'solve') and what not in names()[kind]:
        import difflib
        near = difflib.get_close_matches(what, names()[kind], 3, .5)
        return 'no %s "%s"%s' % ('form' if kind == 'form' else 'type of question', what, '; there is ' + ', '.join('"%s"' % n for n in near) if near else '')
    if kind == 'form':
        for p in target.split(';')[1:]:
            f = p.split('=')[0].strip()
            if '=' not in p or f not in names()[kind][what]:
                return '"%s" has no row "%s"; its rows: %s' % (what, f, ', '.join(names()[kind][what]))
    if kind == 'note':
        ref, _, head = what.partition('#')
        subject = note.subject
        if '/' in ref:
            subject, ref = ref.split('/', 1)
        if subject not in _peers:
            _peers[subject] = all_notes(subject)
        to = [n for n in _peers[subject] if ref in getattr(n, 'ref', {}).values()] if ref else [note]
        if not to:
            return 'WARNING no note %s yet: the link is hidden until there is one' % (subject + ' ' + ref)
        if head and not any(head in n.headings() for n in to):
            return 'no heading "%s" in %s' % (head, os.path.basename(to[0].path))
    return None


# signs over a letter, which the letters of a page don't have (between $ signs they do)
LOST = {'\u0304': 'its bar', '\u0305': 'its bar', '\u0307': 'its dot', '\u0308': 'its dots', 'ẋ': 'its dot', 'ẏ': 'its dot', 'ẍ': 'its dots', 'ÿ': 'its dots', 'ȳ': 'its bar'}


def strange(text):
    """characters the calculator has no picture for"""
    cs = sorted(set(c for c in text if ord(c) > 126 and c not in LOST))
    if not cs:
        return []
    r = subprocess.run([SIM, '--cudb-chars'], input=('\n'.join(cs) + '\n').encode(), capture_output=True, timeout=60)
    rows = r.stdout.decode('latin-1').split('\n')
    return [c for c, l in zip(cs, rows) if l.split('|')[0] in ('3f', 'd8', '') or c == 'ᶿ']          # (d8: Casio's box for what it has no picture for)


def words(text):
    """the note's words alone, for its length"""
    t = re.sub(r'```.*?\n```', '', text, flags=re.S)
    return len(re.findall(r'\w+', t))


def check(path, args):
    n = Note(path)
    out = [path]
    if n.title:
        fence = False
        for i, r in enumerate(n.lines):
            if r.startswith('```'):
                fence = not fence
            if fence:
                continue
            for c, name in LOST.items():
                if c in re.sub(r'\$[^$]*\$', '', r):
                    n.bad(n.first + i, 'the calculator shows this letter without %s: write it as maths, $bar(x)$ $dot(x)$ $ddot(x)$' % name)
                    break
            for m in re.finditer(r'^\[[^\]]*\]\((.*)\)\s*$', r):
                w = link_wrong(n, m[1])
                if w:
                    (n.warn if w.startswith('WARNING') else n.wrong).append('line %d: %s' % (n.first + i + 1, w.replace('WARNING ', '')))
            if re.search(r'\]\([a-z]+:', r) and not re.match(r'^\[[^\]]*\]\(.*\)\s*$', r):
                n.bad(n.first + i, 'a link stands on a line of its own')
            if r.count('**') % 2:
                n.bad(n.first + i, 'an odd number of **')
        if sum(r.startswith('```') for r in n.lines) % 2:
            n.wrong.append('a drawing without its closing ```')
        for c in strange(open(path, encoding='utf-8').read()):
            n.wrong.append('the calculator has no character %s (U+%04X)' % (c, ord(c)))
        if not ' '.join(n.head['find']).strip():
            n.warn.append('no find: line: only its own words find it')
        boards = [args.board] if args.board else n.boards
        done = []
        for b in boards:
            text, at = n.text(b)
            if text in done:
                continue
            done.append(text)
            pages(n, b if len(n.boards) > 1 else '', text, at, args, out)
    out += ['  WRONG ' + w for w in dict.fromkeys(n.wrong)] + ['  WARNING ' + w for w in dict.fromkeys(n.warn)]
    return '\n'.join(out), not n.wrong


def pages(n, board, text, at, args, out):
    os.makedirs(args.out, exist_ok=True)
    base = os.path.join(args.out, n.subject + '-' + os.path.splitext(os.path.basename(n.path))[0] + ('-' + board if board else '')
                        + ('-' + args.theme.replace(' ', '') if args.theme else '') + ('-cover' if args.cover else ''))
    tmp = base + '.txt'
    with open(tmp, 'w', encoding='utf-8') as f:
        f.write(text)
    raw = text.encode()
    ref = n.ref.get(board or n.boards[0], '')
    title = (ref + ' ' if ref and not ref.startswith('0') else '') + n.title
    def line_of(byte):
        k = raw[:byte].count(b'\n')
        return at[k] + 1 if k < len(at) else 0
    r = sim(tmp, title, '-1')
    high, view, step, blocks, heads = 0, 1, 1, [], []
    for l in r.stderr.decode('utf-8', 'replace').split('\n'):
        w = l.split()
        if l.startswith('NOTE '):
            high, view, step = int(w[4]), int(w[6]), int(w[8])
        elif l.startswith('BLOCK '):
            blocks.append((int(w[1]), int(w[3]), int(w[5]), int(w[7])))
        elif l.startswith('HEAD '):
            heads.append(int(w[3]))
        elif l.startswith('NFIG '):
            n.wrong.append(re.sub(r'^NFIG drawing at byte (\d+)', lambda m: 'drawing at line %d' % line_of(int(m[1])), l))
        elif l.startswith('WRONG '):
            n.wrong.append(re.sub(r'near byte (\d+)', lambda m: 'line %d' % line_of(int(m[1])), l[6:]))
    if not high:
        n.wrong.append('the simulator could not open it: ' + r.stderr.decode('utf-8', 'replace')[-300:])
        return
    if heads and heads[0] > view * 1.35:
        n.warn.append('the short answer is %.1f screens: about one is right' % (heads[0] / view))
    for row, y, h, s in blocks:
        k = line_of_row(r, row, line_of)
        if h > view and k and n.lines[k - 1 - n.first].startswith('```fig'):
            n.warn.append('a drawing %d high does not fit on a screen (%d)' % (h, view))
    out.append('  %s%d words, %.1f screens, %d drawings and tables' % (board + ': ' if board else '', words(text), high / view, len(blocks)))
    if args.no_picture:
        return
    from PIL import Image, ImageDraw
    import io
    more = {}
    if args.theme:
        more['SIM_THEME'] = args.theme
    if args.cover:
        more['SIM_NOTECOVER'] = '1'
    shots, y = [], 0
    while True:                             # a screen at a time, one line of the last kept
        shots.append(('%d' % y, 'screen %d' % (len(shots) + 1)))
        if y + view >= high:
            break
        y = min(y + view - step, high - view)
    for row, yy, bh, s in blocks:
        for k in range(s):
            shots.append(('%d %d %d' % (yy, row, k), 'drawing at line %d, step %d' % (line_of_row(r, row, line_of), k + 1)))
    with ThreadPoolExecutor(8) as ex:
        pics = list(ex.map(lambda s: sim(tmp, title, s[0], more).stdout, shots))
    ims = [Image.open(io.BytesIO(p)).convert('RGB') for p in pics if p[:2] == b'P6']
    if not ims:
        n.wrong.append('no picture came out')
        return
    w, h, cols = ims[0].width, ims[0].height, min(4, len(ims))
    sheet = Image.new('RGB', (cols * (w + 8) + 8, (len(ims) + cols - 1) // cols * (h + 22) + 8), (120, 120, 120))
    d = ImageDraw.Draw(sheet)
    for i, im in enumerate(ims):
        X, Y = 8 + i % cols * (w + 8), 4 + i // cols * (h + 22)
        d.text((X, Y), shots[i][1], fill=(255, 255, 255))
        sheet.paste(im, (X, Y + 14))
    sheet.save(base + '.png')
    out.append('  picture: ' + os.path.relpath(base + '.png'))


def line_of_row(r, row, line_of):
    m = re.search(r'ROWAT %d (\d+)' % row, r.stderr.decode('utf-8', 'replace'))
    return line_of(int(m[1])) if m else 0


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('what', choices=['check'])
    ap.add_argument('paths', nargs='+')
    ap.add_argument('--board', choices=BOARDS)
    ap.add_argument('--theme')
    ap.add_argument('--cover', action='store_true')
    ap.add_argument('--no-picture', action='store_true')
    ap.add_argument('--out', default=os.path.join(NOTES, 'build'))
    args = ap.parse_args()
    if not os.path.exists(SIM):
        sys.exit('the simulator is not built: cgos/sim/build.sh')
    files = []
    for p in args.paths:
        if os.path.isdir(p):
            files += [os.path.join(p, f) for f in sorted(os.listdir(p)) if f.endswith('.md')]
        else:
            files.append(p)
    ok = True
    for f in files:
        text, good = check(f, args)
        print(text)
        ok &= good
    sys.exit(0 if ok else 1)


if __name__ == '__main__':
    main()
