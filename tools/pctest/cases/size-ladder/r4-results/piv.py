import csv,sys
rows=list(csv.DictReader(open(sys.argv[1],encoding='utf-8'),delimiter='|'))
tags=sys.argv[2].split(',')
by={}
for r in rows:
    t,c=r['case'].split('__',1); by.setdefault(c,{})[t]=r
def f(x,n=1):
    try: return f"{float(x):.{n}f}"
    except: return '-'
order=sorted(by,key=lambda c:({'min':0,'med':1,'max':2}[c.split('_')[0]],c))
print('case | '+' | '.join(tags))
for c in order:
    if 'greatsword' in c: continue
    cells=[]
    for t in tags:
        r=by[c].get(t)
        if not r: cells.append('n/a'); continue
        s=f"{f(r['lag'])}/{f(r['trail'],0)} o{f(r['over'],0)}"
        if '_2h' in c: s+=f" j{f(r['jit'],1)}"
        s+=f" sp{f(r['spin'],0)}"
        if r['held'] not in ('1','1.0'): s+=' DROP'
        cells.append(s)
    print(c.ljust(18)+' | '+' | '.join(cells))
