import re, sys
for log in sys.argv[1:]:
    L = open(log, encoding='utf-8', errors='replace').read().splitlines()
    ph = None; st = {}
    for l in L:
        if 'hsvr.arm_move 7 30' in l and 'Script:' in l: ph = 'static'
        elif re.search(r'Script: \d+ s: hsvr\.arm_move 2 ', l): ph = 'slow'
        elif re.search(r'Script: \d+ s: hsvr\.arm_move 3 ', l): ph = 'fast'
        elif re.search(r'Script: \d+ s: hsvr\.arm_move 1 ', l) and ph == 'fast': ph = None
        if not ph: continue
        d = st.setdefault(ph, {'apart':0,'behind':0,'pull':0,'degs':0,'stopped':0,'held':0,'n':0,'two':0})
        m = re.search(r'Two hands trail: hands ([\d.]+) cm apart for ([\d.]+) on the weapon, weapon ([\d.]+) deg/s, main grip ([\d.]+) cm behind, pull ([\d.]+) N', l)
        if m:
            d['n'] += 1; d['apart'] = max(d['apart'], float(m[1])); d['degs'] = max(d['degs'], float(m[3])); d['behind'] = max(d['behind'], float(m[4])); d['pull'] = max(d['pull'], float(m[5]))
        m = re.search(r'Hold: right point held ([\d.]+) cm.*stopped ([\d.]+) cm', l)
        if m: d['held'] = max(d['held'], float(m[1])); d['stopped'] = max(d['stopped'], float(m[2]))
        m = re.search(r'Two hands: .*hands ([\d.]+) cm apart for', l)
        if m: d['two'] = max(d['two'], float(m[1]))
    print(log.split('/')[-2])
    for k, v in st.items(): print('  %-6s trail n=%d max apart %.1f (Two hands line %.1f), main grip behind %.1f, pull %.0f N, weapon %.0f deg/s, right point held %.1f, stopped %.1f' % (k, v['n'], v['apart'], v['two'], v['behind'], v['pull'], v['degs'], v['held'], v['stopped']))
