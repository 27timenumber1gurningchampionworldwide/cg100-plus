#!/usr/bin/env python3
"""v210work's pictures: a few screens in themes, side by side. v210shots.py DIR (docs/shots/v210work)"""
import os, re, subprocess, sys
from PIL import Image
os.chdir(os.path.dirname(os.path.abspath(__file__)))
import critcalcfixtest as K
SIM = '../sim/build/sim'
THEMES = [('Casio', None), ('Amber', 'Amber'), ('Femboy Dark', 'Femboy Dark'), ('OLED', 'OLED')]
W = '{TOOLS}5'
SHOTS = {
 'linear': K.SOLVE + '2x+3=11);' + W,
 'linear-why': K.SOLVE + '2x+3=11);' + W + '{OK}{DOWN}{OK}',
 'quadratic': K.SOLVE + 'x²-5x+6=0);' + W + '{OK}',
 'factor': '1{CATALOG SQUARE}3' + '2x²+7x+3);' + W,
 'product': K.CMD('diff') + 'x²sx));' + W + '{OK}',
 'parts-why': K.CMD('integrate') + 'xlx));' + W + '{OK}{OK}',
}
def main():
    out = sys.argv[1]; os.makedirs(out, exist_ok=True)
    for name, k in SHOTS.items():
        ims = []
        for label, th in THEMES:
            e = {a: b for a, b in os.environ.items() if not a.startswith('SIM_')}
            e.update(SIM_APP='os', SIM_SUBJ='maths')
            if th: e['SIM_THEME'] = th
            r = subprocess.run([SIM] + K.keys(k).split(), env=e, capture_output=True)
            p = '/tmp/v210shot.ppm'; open(p, 'wb').write(r.stdout); ims.append(Image.open(p).convert('RGB'))
        w, h = ims[0].size
        s = Image.new('RGB', (2 * w + 8, 2 * h + 8), (128, 128, 128))
        for i, im in enumerate(ims): s.paste(im, ((i % 2) * (w + 8), (i // 2) * (h + 8)))
        s.save(os.path.join(out, name + '.png'))
main()
