"""Real-play calibration: per held weapon, the same lag/trail numbers the size-ladder
Expect measures produce, read from a deep log's frames.csv.

usage: python real_play.py <frames.csv> <labels.txt>
labels.txt: lines "t0 t1 size label" (seconds on the log clock); a weapon run is
labelled by the line its middle falls in.

1H (two_hands 0): like one_gap_r_* / one_turn_r_*: median r_lag_cm / r_turn_deg in
hand-speed bins slow <1, mid 1-3, fast >3 m/s (speed of r_target per tick).
2H (two_hands 1): like two_hold_lag_mean / two_turn_mean: means of r_lag_cm /
r_turn_deg over every two-hand tick, plus the same mid/fast medians.
Hand speed: p50 / p90 of r_target speed over ticks above 1 m/s.
"""
import csv, sys, math, statistics as st

def load_labels(p):
    out = []
    for ln in open(p):
        ln = ln.strip()
        if not ln or ln.startswith('#'):
            continue
        a = ln.split(None, 3)
        out.append((float(a[0]), float(a[1]), a[2], a[3]))
    return out

def med(v):
    return st.median(v) if v else float('nan')

def pct(v, q):
    if not v:
        return float('nan')
    v = sorted(v)
    return v[min(len(v) - 1, int(q * len(v)))]

def main():
    frames, labels = sys.argv[1], load_labels(sys.argv[2])
    rd = csv.reader(open(frames, newline=''))
    hdr = next(rd)
    ix = {}
    for i, h in enumerate(hdr):
        ix.setdefault(h, i)
    need = ['t', 'r_item', 'r_target_x', 'r_target_y', 'r_target_z', 'r_lag_cm', 'r_turn_deg', 'two_hands', 'r_capped',
            'r_item_wx', 'r_item_wy', 'r_item_wz', 'r_sliding', 'r_drawing']
    runs = []
    cur = None
    prev = None
    for row in rd:
        try:
            t = float(row[ix['t']])
        except ValueError:
            continue
        item = row[ix['r_item']]
        if not item.startswith('ModularWeaponBP') or 'Flail' in item:
            cur = None
            prev = None
            continue
        if cur is None or cur['item'] != item:
            cur = {'item': item, 't0': t, 't1': t, 'one': [[], [], []], 'oneT': [[], [], []], 'two': [], 'twoT': [], 'two_b': [[], [], []],
                   'two_bT': [[], [], []], 'sp1': [], 'sp2': [], 'cap1': 0, 'n1': 0, 'cap2': 0, 'n2': 0, 'w1': [], 'w2': []}
            runs.append(cur)
            prev = None
        cur['t1'] = t
        p = (float(row[ix['r_target_x']]), float(row[ix['r_target_y']]), float(row[ix['r_target_z']]))
        lag, turn = float(row[ix['r_lag_cm']]), float(row[ix['r_turn_deg']])
        two = row[ix['two_hands']] not in ('0', '')
        slide = row[ix['r_sliding']] not in ('0', '') or row[ix['r_drawing']] not in ('0', '')
        capped = row[ix['r_capped']] not in ('0', '')
        w = math.sqrt(sum(float(row[ix[k]]) ** 2 for k in ('r_item_wx', 'r_item_wy', 'r_item_wz')))
        if prev is not None and 1e-4 < t - prev[0] < 0.1 and not slide:
            sp = math.dist(p, prev[1]) / (t - prev[0]) / 100.0
            b = 0 if sp < 1 else 1 if sp < 3 else 2
            if two:
                cur['two'].append(lag); cur['twoT'].append(turn)
                cur['two_b'][b].append(lag); cur['two_bT'][b].append(turn)
                cur['n2'] += 1; cur['cap2'] += capped
                if sp >= 1: cur['sp2'].append(sp); cur['w2'].append(w)
            else:
                cur['one'][b].append(lag); cur['oneT'][b].append(turn)
                cur['n1'] += 1; cur['cap1'] += capped
                if sp >= 1: cur['sp1'].append(sp); cur['w1'].append(w)
        prev = (t, p)
    print('size|label|item|t0|t1|1H_s|lag_mid|trail_mid|lag_fast|trail_fast|n_mid|n_fast|cap1%|hand_p50|hand_p90|w1_p90|2H_s|lag2_mean|trail2_mean|lag2_mid|trail2_mid|lag2_fast|trail2_fast|cap2%|hand2_p50|hand2_p90|w2_p90')
    for r in runs:
        if r['t1'] - r['t0'] < 3:
            continue
        mid = 0.5 * (r['t0'] + r['t1'])
        lab = next(((s, l) for a, b, s, l in labels if a <= mid <= b), ('?', '?'))
        f = lambda x: '%.1f' % x if x == x else '-'
        print('|'.join([lab[0], lab[1], r['item'].replace('ModularWeaponBP_C_', ''), '%.0f' % r['t0'], '%.0f' % r['t1'],
                        '%.1f' % (r['n1'] / 72.0), f(med(r['one'][1])), f(med(r['oneT'][1])), f(med(r['one'][2])), f(med(r['oneT'][2])),
                        str(len(r['one'][1])), str(len(r['one'][2])), f(100.0 * r['cap1'] / max(1, r['n1'])),
                        f(pct(r['sp1'], .5)), f(pct(r['sp1'], .9)), f(pct(r['w1'], .9)),
                        '%.1f' % (r['n2'] / 72.0), f(st.mean(r['two']) if r['two'] else float('nan')), f(st.mean(r['twoT']) if r['twoT'] else float('nan')),
                        f(med(r['two_b'][1])), f(med(r['two_bT'][1])), f(med(r['two_b'][2])), f(med(r['two_bT'][2])),
                        f(100.0 * r['cap2'] / max(1, r['n2'])), f(pct(r['sp2'], .5)), f(pct(r['sp2'], .9)), f(pct(r['w2'], .9))]))

main()
