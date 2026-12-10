import re,glob,os,sys,statistics as st
P=sys.argv.pop(1)  # folder holding the suite folders (HalfSwordDecomp\private)
for pat in sys.argv[1:]:
  for log in sorted(glob.glob(P+"/"+pat+"/HalfSwordVR.log")):
    t0=None;tz=None;V=[];bob=[];F=[]
    for l in open(log,encoding="utf-8",errors="replace"):
        m=re.match(r"\[\s*([\d.]+)\]",l)
        if not m: continue
        t=float(m.group(1))
        if t0 is None and "hsvr.mark" in l and "Script:" in l: t0=t
        if t0 is None or "AiSee:" not in l or "| AI:" not in l or " foe " not in l: continue
        ai=l.split("| AI:",1)[1]
        g=lambda k: float(re.search(r"\b%s (\S+)"%k,ai).group(1))
        mz=float(re.search(r"moveTo \(\S+?,\S+?,(-?\d+)\)",ai).group(1))
        ap=g("approach")
        if ap==0: tz=mz
        bob.append(g("bob"))
        if ap>300 and tz is not None: V.append((mz-tz)/ap)
        fo=l.split("| AI:")[0]
        dd=re.search(r"dodging (\S+)",fo); F.append(float(dd.group(1)) if dd else 0)
    print(f"{os.path.basename(os.path.dirname(log)):13} backoff lines {len(V):3} vertical dir median {st.median(V) if V else 0:+.2f}  share pointing >10deg down {sum(v<-0.17 for v in V)/max(1,len(V)):.2f}   foe bob {st.mean(bob):.2f} foe dodging {st.mean(F):.2f}")
