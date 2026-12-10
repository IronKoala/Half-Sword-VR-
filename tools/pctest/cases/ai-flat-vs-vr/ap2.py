import re,glob,os,sys,statistics as st
P=sys.argv.pop(1)  # folder holding the suite folders (HalfSwordDecomp\private)
for pat in sys.argv[1:]:
  for log in sorted(glob.glob(P+"/"+pat+"/HalfSwordVR.log")):
    t0=None;R={"guard":[],"cuts":[]}
    for l in open(log,encoding="utf-8",errors="replace"):
        m=re.match(r"\[\s*([\d.]+)\]",l)
        if not m: continue
        t=float(m.group(1))
        if t0 is None and "hsvr.mark" in l and "Script:" in l: t0=t
        if t0 is None or "AiSee:" not in l or "| AI:" not in l or " foe " not in l: continue
        r=t-t0
        if r<0.7 or r>60.7: continue
        ai=l.split("| AI:",1)[1]
        g=lambda k: float(re.search(r"\b%s (\S+)"%k,ai).group(1))
        if g("failed")>0: continue
        R["guard" if r<30.7 else "cuts"].append((g("approach"),g("level"),g("range")))
    out=[]
    for ph,x in R.items():
        if x: out.append(f"{ph} n{len(x):3} appr {st.mean(a for a,_,_ in x):4.0f} med {st.median(a for a,_,_ in x):4.0f} level {st.mean(b for _,b,_ in x):.2f}")
    print(f"{os.path.basename(os.path.dirname(log)):13}"," | ".join(out))
