import re, sys
# usage: excerpt.py LOG OUT
log, out = sys.argv[1], sys.argv[2]
L = open(log, encoding='utf-8', errors='replace').read().splitlines()
start = next((i for i,l in enumerate(L) if 'hsvr.give_weapon passport' in l), None)
if start is None:
    start = next(i for i,l in enumerate(L) if 'Two hands' in l) - 5
end = next((i for i,l in enumerate(L) if i>start and 'Case: end' in l), len(L)-1)
pat = re.compile(r"Two hands trail:|Two hands:|on his arm's drive|Pavise:|\] Hold:|\] Grip:|no longer collide|touch|contact|own body|own-body|EXPECT|Script: [0-9]+ s: hsvr\.(arm_move|two_reset|expect|squeeze|give_weapon)|Script:   |right hand now holds|Case: end|Swing:", re.I)
sel = [l for l in L[start:end+1] if pat.search(l)]
open(out,'w',encoding='utf-8').write('\n'.join(sel)+'\n')
# summary
apart = [(float(m.group(1)), float(m.group(2)), l[:12]) for l in L[start:end+1] for m in [re.search(r'hands ([0-9.]+) cm apart for ([0-9.]+) (?:cm )?on the weapon', l)] if m]
mx = max(apart) if apart else None
print(out, len(sel), 'lines; max apart', mx, 'n', len(apart))
