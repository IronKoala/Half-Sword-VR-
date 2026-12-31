"""openings.py <bare.png> <helmet.png> [...]  [--out sheet.png]
Each picture has both eyes side by side. What differs from the bare-headed one is helmet; the rest is opening.
Straight ahead (the middle 40 % by 25 % of the view): share both eyes see out of, share only one does, and how much of the
opening the two share (crossed slits share little). OK = both eyes see out, together, straight ahead."""
import sys, numpy as np
from PIL import Image, ImageFilter
a = sys.argv[1:]; out = None
if '--out' in a: i = a.index('--out'); out = a[i + 1]; del a[i:i + 2]
def eyes(f):
    im = Image.open(f).convert('RGB').filter(ImageFilter.GaussianBlur(2)); w, h = im.size
    return [np.asarray(im.crop(b).resize((200, 200)), float) for b in ((0, 0, w // 2, h), (w // 2, 0, w, h))]
bare = eyes(a[0]); rows = []; bad = 0
for f in a[1:]:
    e = eyes(f)
    o = [np.abs(x - y).max(-1) < 14 for x, y in zip(e, bare)]
    o = [np.asarray(Image.fromarray((m * 255).astype(np.uint8)).filter(ImageFilter.MedianFilter(5))) > 127 for m in o]
    L, R = [m & (b.max(-1) > 45) for m, b in zip(o, bare)] # where the bare view is dark, helmet and room look alike: not counted
    L, R = L[75:125, 60:140], R[75:125, 60:140]
    both, one = (L & R).mean() * 100, (L ^ R).mean() * 100
    meet = 100 * (L & R).sum() / max(1, (L | R).sum()) # of all that either eye sees out of there, how much both do
    ok = both >= 4 and meet >= 35; bad += not ok
    print('%-4s both %5.1f one %5.1f shared %3.0f%% %s' % ('OK' if ok else 'BAD', both, one, meet, f.replace('\\', '/').split('/')[-1]))
    m = np.zeros((200, 200, 3), np.uint8); m[o[0]] = (230, 60, 60); m[o[1]] = (60, 200, 230); m[o[0] & o[1]] = (255, 255, 255)
    rows.append(np.concatenate([e[0].astype(np.uint8), e[1].astype(np.uint8), m], 1))
if out: Image.fromarray(np.concatenate(rows, 0)).save(out)
sys.exit(bad > 0)
