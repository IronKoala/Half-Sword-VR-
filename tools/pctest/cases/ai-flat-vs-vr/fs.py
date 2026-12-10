import re,glob,os,sys,statistics as st
P=sys.argv.pop(1)  # folder holding the suite folders (HalfSwordDecomp\private)
def num(ai,k):
    mm=re.search(r"\b%s (-?[\d.]+(?:e[+-]?\d+)?)"%k,ai); return float(mm.group(1)) if mm else None
for pat in sys.argv[1:]:
  for log in sorted(glob.glob(P+"/"+pat+"/HalfSwordVR.log")):
    t0=None; rows={"guard":[],"cuts":[]}; you0=None
    for l in open(log,encoding="utf-8",errors="replace"):
        m=re.match(r"\[\s*([\d.]+)\]",l)
        if not m: continue
        t=float(m.group(1))
        if t0 is None and "hsvr.mark" in l and "Script:" in l: t0=t
        if t0 is None or "AiSee:" not in l or "| AI:" not in l or " foe " not in l: continue
        r=t-t0
        if r<0.7 or r>60.7: continue
        ai=l.split("| AI:",1)[1]
        d=num(ai,"dist")
        if d is None or d>5000: continue
        fa=re.search(r"foeAt \((-?\d+),(-?\d+)\) youAt \((-?\d+),(-?\d+)\)",ai)
        fx,fy,yx,yy=map(float,fa.groups())
        if you0 is None: you0=(yx,yy)
        ym=((yx-you0[0])**2+(yy-you0[1])**2)**.5
        mt=re.search(r"moveTo \((-?\d+),(-?\d+),",ai); mx,my=map(float,mt.groups())
        mtd=((mx-yx)**2+(my-yy)**2)**.5
        rows["guard" if r<30.7 else "cuts"].append(dict(d=d,ym=ym,mtd=mtd,ap=num(ai,"approach"),failed=num(ai,"failed"),eyes=num(ai,"eyes"),vis=num(ai,"vis"),aggr=num(ai,"aggr"),threat=num(ai,"threat"),level=num(ai,"level"),pain=num(ai,"pain"),mode=num(ai,"mode"),hon=num(ai,"honor"),san=num(ai,"sanity"),brav=num(ai,"bravery")))
    case=os.path.basename(os.path.dirname(log))
    for ph,R in rows.items():
        if not R: continue
        f=lambda k: st.mean(x[k] for x in R)
        print(f"{case:13}{ph:5} dist {f('d'):4.0f} youMoved {f('ym'):4.0f} moveTo-you {f('mtd'):4.0f} appr {f('ap'):4.0f} failed {f('failed'):.2f} eyes {f('eyes'):.2f} vis {f('vis'):.2f} aggr {f('aggr'):.2f} AIthreat {f('threat'):.2f} level {f('level'):.2f} pain {f('pain'):.2f} | H{R[0]['hon']:.2f} S{R[0]['san']:.2f} B{R[0]['brav']:.2f}")
