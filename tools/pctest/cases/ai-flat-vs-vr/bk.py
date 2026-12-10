import re,glob,os,sys
P=sys.argv.pop(1)  # folder holding the suite folders (HalfSwordDecomp\private)
for pat in sys.argv[1:]:
  for log in sorted(glob.glob(P+"/"+pat+"/HalfSwordVR.log")):
    t0=None;L=[]
    for l in open(log,encoding="utf-8",errors="replace"):
        m=re.match(r"\[\s*([\d.]+)\]",l)
        if not m: continue
        t=float(m.group(1))
        if t0 is None and "hsvr.mark" in l and "Script:" in l: t0=t
        if t0 is None or "AiSee:" not in l or "| AI:" not in l or " foe " not in l: continue
        ai=l.split("| AI:",1)[1]
        ap=float(re.search(r"approach (\S+)",ai).group(1)); fl=float(re.search(r"failed (\S+)",ai).group(1))
        mz=float(re.search(r"moveTo \(\S+?,\S+?,(-?\d+)\)",ai).group(1))
        L.append((t-t0,ap,fl,mz))
    big=[i for i,x in enumerate(L) if x[1]>300]
    # episodes: first line of each run of approach>300
    eps=[i for i in big if i==0 or L[i-1][1]<=300]
    res=[]
    for i in eps:
        nxt=[x for x in L[i:i+15]]
        res.append((round(L[i][0],1),round(L[i][1]),L[i][3],max(x[2] for x in nxt)))
    print(os.path.basename(os.path.dirname(log)), "backoff episodes", len(eps), "->failed within 1.5s:", sum(1 for r in res if r[3]>0), " moveTo z:", sorted(set(r[2] for r in res))[:12])
