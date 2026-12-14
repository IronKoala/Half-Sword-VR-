"""Summarise advancing-point cases: python adv.py <results folder> (each case folder holds HalfSwordVR.log)."""
import os, re, sys, collections, math

def case(path):
    log = os.path.join(path, 'HalfSwordVR.log')
    if not os.path.exists(log): return None
    s = collections.Counter(); bones = collections.Counter(); modes = collections.Counter()
    caps = []; dists = []; foe_dmg = 0.0; you_dmg = 0.0; tipmin = 1e9; first_hurt = None; mark = None
    for line in open(log, errors='replace'):
        m = re.match(r'\[\s*([\d.]+)\]', line)
        if not m: continue
        t = float(m.group(1))
        if 'Script: hsvr.mark' in line or 'hsvr.mark' in line and mark is None: mark = mark or t
        if 'Pose: capsule velocity' in line:
            mm = re.search(r'velocity \((-?\d+), (-?\d+),', line); caps.append(math.hypot(int(mm.group(1)), int(mm.group(2))))
        elif 'Body hit: Willie' in line:
            mm = re.search(r'health ([\d.]+) -> ([\d.]+)', line)
            if mm:
                d = float(mm.group(1)) - float(mm.group(2))
                if d > 0: foe_dmg += d; first_hurt = first_hurt or t
        elif 'Player hit:' in line:
            mm = re.search(r'health ([\d.]+) -> ([\d.]+)', line)
            if mm: you_dmg += max(0.0, float(mm.group(1)) - float(mm.group(2)))
        elif 'Stab: #' in line and 'hit Willie' in line:
            mm = re.search(r'bone (\S+) ', line); bones[mm.group(1) if mm else '?'] += 1; s['stab'] += 1
        elif 'Threat: tip' in line: s['tip'] += 1; mm = re.search(r'tip (\d+) cm', line); tipmin = min(tipmin, int(mm.group(1)))
        elif 'Threat: blade held' in line: s['held'] += 1
        elif 'defends: aim' in line: s['defend'] += 1
        elif 'Guard: blow' in line:
            if 'he parries' in line or 'leans' in line: s['parry'] += 1
            if 'your point' in line:
                s['point'] += 1
                if 'beats' in line: s['beat'] += 1
                if 'steps off' in line: s['side'] += 1
                if 'weave' in line: s['weave'] += 1
                mm = re.search(r'skill ([\d.]+)', line); s['skill'] = float(mm.group(1)) if mm else s['skill']
        elif "beat done" in line: s['riposte'] += 1
        elif "step off your point's line done" in line:
            mm = re.search(r'done: (-?\d+) cm', line); s['sidecm'] += int(mm.group(1)) if mm else 0; s['sidedone'] += 1
        elif 'hand raised for his beat' in line: s['raised'] += 1
        elif 'AiSee:' in line and ' foe ' in line and 'actR' in line and s['beat']:
            mm = re.search(r' actR (\S+) actL (\S+)', line)
            if mm: s['actlines'] += 1; s['act'] += 1 if (mm.group(1) == '1' or mm.group(2) == '1') else 0
        elif 'Stuck:' in line and 'is lodged' in line: s['lodged'] += 1
        elif 'FoeAim:' in line: s['foeswing'] += 1
        elif 'AiSee:' in line and 'DED 0' in line:
            mm = re.search(r' mode (\S+)', line.split('| AI:')[1]); modes[mm.group(1)] += 1
            mm = re.search(r' dist (\S+)', line.split('| AI:')[1]); dists.append(float(mm.group(1)))
            if ' failed 1' in line: s['failed'] += 1
            s['aisee'] += 1
    capmax = max(caps) if caps else 0
    return dict(capmax=round(capmax), foe_dmg=round(foe_dmg, 1), you_dmg=round(you_dmg, 1), stab=s['stab'], bones=dict(bones.most_common(4)),
                lodged=s['lodged'], tip=s['tip'], tipmin=tipmin if tipmin < 1e9 else '-', held=s['held'], defend=s['defend'], parry=s['parry'], point=s['point'], beat=s['beat'], side=s['side'], weave=s['weave'], riposte=s['riposte'], skill=s['skill'], sidecm=s['sidecm'], sidedone=s['sidedone'], raised=s['raised'], hands_up=f"{s['act']}/{s['actlines']}",
                foeswing=s['foeswing'], modes=dict(modes), mindist=round(min(dists)) if dists else '-', failed=f"{s['failed']}/{s['aisee']}")

root = sys.argv[1]
for name in sorted(os.listdir(root)):
    p = os.path.join(root, name)
    if os.path.isdir(p):
        r = case(p)
        if r: print(name, r)
