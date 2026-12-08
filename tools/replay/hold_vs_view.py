"""Held item against the view while walking (thread "Stop held weapons jittering").
Usage: python hold_vs_view.py <frames.csv>...   (log_frames=1 output, logs/deep-*/frames.csv)
For each file, over frames where the capsule moves > 50 cm/s with an item in the right hand:
 - p95 of the frame-to-frame second difference (cm) of the hold's target and of the item, relative to
   the capsule (what the view is placed from) and to the head, with the item shifted 0..2 frames.
   A target/item that moves with the view has a small value; one a frame behind shakes by speed x frame-time changes.
No pandas needed."""
import csv, math, sys

def load(path):
    with open(path, newline='') as f:
        r = csv.reader(f)
        head = next(r)
        idx = {}
        for i, h in enumerate(head):
            idx.setdefault(h, i)
        rows = [row for row in r]
    def col(name):
        i = idx.get(name)
        out = []
        for row in rows:
            try: out.append(float(row[i]))
            except Exception: out.append(float('nan'))
        return out
    def vec(n):
        return list(zip(col(n + '_x'), col(n + '_y'), col(n + '_z')))
    item = [row[idx['r_item']] if idx.get('r_item') is not None and idx['r_item'] < len(row) else '' for row in rows]
    return col('t'), col('dt'), vec('actor'), vec('head'), vec('r_target'), vec('r_grip'), item, col('r_lag_cm')

def p95(v):
    v = sorted(x for x in v if x == x)
    return v[int(0.95 * (len(v) - 1))] if v else float('nan')

def hf(seq, ks):
    out = []
    for k in ks:
        if k < 1 or k + 1 >= len(seq): continue
        a, b, c = seq[k - 1], seq[k], seq[k + 1]
        out.append(math.sqrt(sum((a[j] - 2 * b[j] + c[j]) ** 2 for j in range(3))))
    return out

for path in sys.argv[1:]:
    t, dt, actor, head, tgt, grip, item, lag = load(path)
    n = len(t)
    ks = []
    speeds = []
    for k in range(3, n - 4):
        if not item[k] or item[k] != item[k + 2] or not (dt[k] > 0): continue
        s = math.hypot(actor[k][0] - actor[k - 1][0], actor[k][1] - actor[k - 1][1]) / dt[k]
        if s > 50 and all(x == x for x in grip[k + 2]) and all(x == x for x in tgt[k]):
            ks.append(k); speeds.append(s)
    if not ks:
        print(path, ': no walking frames with a held item'); continue
    sub = lambda A, B, s: [tuple(A[min(n - 1, k + s)][j] - B[k][j] for j in range(3)) for k in range(n)]
    line = [f'{path}: {len(ks)} walking frames, speed median {sorted(speeds)[len(speeds)//2]:.0f} cm/s, fps {1/sorted(dt[k] for k in ks)[len(ks)//2]:.0f}']
    line.append(f'  target-actor p95 {p95(hf(sub(tgt, actor, 0), ks)):.2f}   target-head {p95(hf(sub(tgt, head, 0), ks)):.2f}')
    for s in (0, 1, 2):
        line.append(f'  item[i+{s}]-actor[i] p95 {p95(hf(sub(grip, actor, s), ks)):.2f}   item[i+{s}]-head[i] {p95(hf(sub(grip, head, s), ks)):.2f}')
    line.append(f'  logged lag median {sorted(lag[k] for k in ks)[len(ks)//2]:.1f} cm')
    print('\n'.join(line))
