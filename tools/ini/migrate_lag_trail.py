"""Moves his pose_kind_* tuning onto the split lag/trail keys: lag_* = trail_* = his old stiff_*; stop/turn kept.
Usage: migrate_ini.py <in.ini> <default.ini> <out.ini>. The block goes right after pose_kind_med_at, with the default
ini's explanation; every old pose_kind_<kind>_* line elsewhere is dropped. Checks the mapping after writing."""
import re, sys
src, dflt, dst = sys.argv[1:4]
lines = open(src, encoding='utf-8', newline='').read().splitlines(keepends=True)
kv = {}
for l in lines:
    s = l.strip()
    if s and s[0] not in ';#[' and '=' in s:
        k, _, v = s.partition('='); kv[k.strip()] = v.strip()
kinds = ["sword1h","sword2h","mace1h","mace2h","axe1h","axe2h","polearm"]
order = ["lag_small","lag_big","trail_small","trail_big","stop_small","stop_big","turn_small","turn_big",
         "lag_two_small","lag_two_big","trail_two_small","trail_two_big","stop_two_small","stop_two_big",
         "lag_med","trail_med","stop_med","turn_med","lag_two_med","trail_two_med","stop_two_med"]
def old(k, v):
    o = v.replace('lag', 'stiff').replace('trail', 'stiff')
    d = '-1' if 'med' in v else '1'
    return kv.get(f'pose_kind_{k}_{o}', d)
# only the hold keys this script writes (and the old stiff ones); other per-kind keys (e.g. _cap_) are left where they are
kind_re = re.compile(r'^\s*pose_kind_(%s)_(stiff|lag|trail|stop|turn)_' % '|'.join(kinds))
out = [l for l in lines if not kind_re.match(l)]
# the explanation from the default ini (comment lines just above pose_kind_tuning)
d = open(dflt, encoding='utf-8').read().splitlines(keepends=True)
i = next(n for n, l in enumerate(d) if l.startswith('pose_kind_tuning='))
j = i
while d[j - 1].startswith(';'): j -= 1
expl = d[j:i]
block = []
for k in kinds:
    block.append(';\n')
    block += [f'pose_kind_{k}_{v}={old(k, v)}\n' for v in order]
t = next(n for n, l in enumerate(out) if l.strip().startswith('pose_kind_tuning='))
m = next(n for n, l in enumerate(out) if l.strip().startswith('pose_kind_med_at='))
# old note above pose_kind_tuning (if any) replaced by the new one
a = t
while a > 0 and out[a - 1].startswith(';') and 'Per weapon kind' in ''.join(out[a-20 if a>20 else 0:t]): a -= 1
if not any('Per weapon kind' in x for x in out[max(0,t-20):t]): a = t
out = out[:a] + expl + out[t:m + 1] + block + out[m + 1:]
eol = '\r\n' if lines and lines[0].endswith('\r\n') else '\n'
out = [l.rstrip('\r\n') + eol if l.endswith('\n') else l for l in out]
open(dst, 'w', encoding='utf-8', newline='').write(''.join(out))
# check
nv = {}
for l in out:
    s = l.strip()
    if s and s[0] not in ';#[' and '=' in s:
        k, _, v = s.partition('='); nv[k.strip()] = v.strip()
for k in kinds:
    for v in order:
        assert nv[f'pose_kind_{k}_{v}'] == old(k, v)
gone = [k for k in kv if k not in nv]
assert all(re.match(r'pose_kind_\w+_stiff_', k) for k in gone), gone
for k in kv:
    if k in nv and not kind_re.match(k + '='): assert kv[k] == nv[k], k
print('ok: %d keys dropped (all old stiff), %d kind keys written' % (len(gone), len(kinds) * len(order)))
for k in kinds:
    ch = [f'{v}={nv[f"pose_kind_{k}_{v}"]}' for v in order if nv[f'pose_kind_{k}_{v}'] not in ('1', '-1')]
    print(k, ' '.join(ch))
