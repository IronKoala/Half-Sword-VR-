import re,glob,os,sys
P=sys.argv.pop(1)  # folder holding the suite folders (HalfSwordDecomp\private)
for pat in sys.argv[1:]:
  for log in sorted(glob.glob(P+"/"+pat+"/HalfSwordVR.log")):
    t0=None;st=[];foe=[];stance=0
    for l in open(log,encoding="utf-8",errors="replace"):
        m=re.match(r"\[\s*([\d.]+)\]",l)
        if not m: continue
        t=float(m.group(1))
        if t0 is None and "hsvr.mark" in l and "Script:" in l: t0=t
        if t0 is None or "AiSee:" not in l: continue
        r=t-t0
        if r<0.7 or r>30.7: continue
        if " you:" in l:
            mm=re.search(r"stance (\S+)",l); stance=float(mm.group(1)) if mm else 0; st.append(stance)
        elif "| AI:" in l and " foe " in l:
            ai=l.split("| AI:",1)[1]
            g=lambda k: float(re.search(r"\b%s (\S+)"%k,ai).group(1))
            d=g("dist"); 
            if d>5000: continue
            foe.append((stance, abs(g("lookDot"))>=0.9, 65<=d<=265, g("threatened"), d))
    n=len(foe)
    f=lambda i: sum(1 for x in foe if x[i])/n
    allc=sum(1 for x in foe if x[0]>0.5 and x[1] and x[2])/n
    print(f"{os.path.relpath(os.path.dirname(log),P):26} stance {f(0):.2f} look>=.9 {f(1):.2f} inwindow {f(2):.2f} all3 {allc:.2f} threatened {sum(x[3] for x in foe)/n:.2f}")
