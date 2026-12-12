import re, sys
# usage: phase2.py LOG... ; prints per-phase maxima, the second-hand grab lines, expects of two_line/two_off/mount_off
for log in sys.argv[1:]:
    L = open(log, encoding='utf-8', errors='replace').read().splitlines()
    ph = None; st = {}; grabs = []; ex = []
    for l in L:
        if re.search(r'Script: \d+ s: hsvr\.arm_move 7 30', l) and ph is None: ph = 'static'
        elif re.search(r'Script: \d+ s: hsvr\.arm_move 2 ', l): ph = 'slow'
        elif re.search(r'Script: \d+ s: hsvr\.arm_move 3 ', l): ph = 'fast'
        elif re.search(r'Script: \d+ s: hsvr\.arm_move 1 ', l) and ph == 'fast': ph = 'after'
        if re.search(r'Two hands: left (hand takes|grip squeezed)', l): grabs.append(l)
        if re.search(r'EXPECT (PASS|FAIL): (two_hand|two_line_max|two_off_max|mount_off_l|mount_beside)', l): ex.append(l)
        if ph not in ('static', 'slow', 'fast'): continue
        d = st.setdefault(ph, {'apart':(0,0),'behind':0,'n':0})
        m = re.search(r'hands ([\d.]+) cm apart for ([\d.]+) (?:cm )?on the weapon', l)
        if m and float(m[1]) > d['apart'][0]: d['apart'] = (float(m[1]), float(m[2]))
        m = re.search(r'main grip ([\d.]+) cm behind', l)
        if m: d['n'] += 1; d['behind'] = max(d['behind'], float(m[1]))
    print('==', log.replace('\\','/').split('/')[-2])
    for g in grabs: print('  GRAB', re.sub(r'^\[ *([\d.]+)\] \[t\d+\] ', r'\1 ', g)[:220])
    for k in ('static','slow','fast'):
        if k in st: v = st[k]; print('  %-6s max hands %.1f cm apart for %.1f; max main grip %.1f cm behind (%d trail lines)' % (k, v['apart'][0], v['apart'][1], v['behind'], v['n']))
    for e in ex: print('  ', re.sub(r'^\[ *([\d.]+)\] \[t\d+\] ', r'\1 ', e)[:200])
