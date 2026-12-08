"""Read the CapDiag lines (dev_cap_diag=1) of a run folder's cases during the swing replay: how often each hand's pull and turn
sit at their caps, the drives, and how the lag splits. Usage: python capdiag.py <run folder>"""
import os, re, sys, statistics as st

NUM = r"(-?[\d.]+)"

def kv(s):
    return {k: float(v) for k, v in re.findall(r"([A-Za-z_][A-Za-z_0-9]*) (-?[\d.]+)", s)}

def window(lines):
    t0 = t1 = None
    for l in lines:
        m = re.match(r"\[\s*([\d.]+)\]", l)
        if not m:
            continue
        t = float(m.group(1))
        if t0 is None and re.search(r"Script: .*hsvr\.(two_reset|spin_reset)", l):
            t0 = t
        if re.search(r"Script: .*hsvr\.ctl_replay off", l):
            t1 = t
    return t0, t1

def mean(xs):
    return st.mean(xs) if xs else float("nan")

def pct(xs):
    return 100.0 * sum(1 for x in xs if x) / len(xs) if xs else float("nan")

def one_case(path):
    lines = open(path, encoding="utf-8", errors="replace").read().splitlines()
    t0, t1 = window(lines)
    rows1, rows2 = [], []
    for l in lines:
        m = re.match(r"\[\s*([\d.]+)\].*CapDiag([12]): (.*)", l)
        if not m:
            continue
        t = float(m.group(1))
        if t0 is not None and t < t0 or t1 is not None and t > t1:
            continue
        if m.group(2) == "1":
            rows1.append(kv(m.group(3)))
        else:
            parts = m.group(3).split("|")
            head, mm, oo, tail = kv(parts[0]), kv(parts[1]), kv(parts[2]), kv(parts[3])
            rows2.append((head, mm, oo, tail))
    out = {}
    if rows2:
        h = [r[0] for r in rows2]
        m_ = [r[1] for r in rows2]
        o_ = [r[2] for r in rows2]
        out["two"] = True
        out["n"] = len(rows2)
        out["turner_is_main"] = pct([x["main"] == x["turner"] for x in h])
        out["tmult"] = mean([x["tmult"] for x in h])
        for tag, rr in (("m", m_), ("o", o_)):
            out[f"{tag}_F_cap%"] = pct([x["F"] >= 0.999 * x["pos_max"] for x in rr])
            out[f"{tag}_T_cap%"] = pct([x["rot_max"] > 0 and x["T"] >= 0.999 * x["rot_max"] for x in rr])
            for k in ("lag", "deg", "pos_k", "pos_max", "F", "rot_k", "rot_max", "T", "K", "C", "a_max", "K_cap", "m_arm", "gain", "ts"):
                out[f"{tag}_{k}"] = mean([x[k] for x in rr])
        out["m_full"] = mean([x["full"] for x in m_])
        out["m_carry"] = mean([x["carry"] for x in m_])
        out["m_need"] = mean([x["need"] for x in m_])
        out["I1"] = mean([r[3]["I1"] for r in rows2])
        out["spacing"] = mean([r[3]["spacing"] for r in rows2])
        capT = [x["lag"] for x in m_ if x["rot_max"] > 0 and x["T"] >= 0.999 * x["rot_max"]]
        free = [x["lag"] for x in m_ if not (x["rot_max"] > 0 and x["T"] >= 0.999 * x["rot_max"])]
        out["m_lag_when_Tcap"] = mean(capT)
        out["m_lag_else"] = mean(free)
        capF = [x["lag"] for x in m_ if x["F"] >= 0.999 * x["pos_max"]]
        out["m_lag_when_Fcap"] = mean(capF)
    elif rows1:
        out["two"] = False
        out["n"] = len(rows1)
        out["F_cap%"] = pct([x["F"] >= 0.999 * x["pos_max"] for x in rows1])
        out["T_cap%"] = pct([x["rot_max"] > 0 and x["T"] >= 0.999 * x["rot_max"] for x in rows1])
        for k in ("lag", "deg", "pos_k", "pos_c", "pos_max", "F", "rot_k", "rot_c", "rot_max", "full", "carry", "need", "T", "K", "C", "a_max", "K_cap",
                  "m_arm", "gain", "ts", "I", "mu_h", "mu_f", "edge"):
            out[k] = mean([x[k] for x in rows1])
        out["lag_when_Tcap"] = mean([x["lag"] for x in rows1 if x["T"] >= 0.999 * x["rot_max"]])
        out["deg_when_Tcap"] = mean([x["deg"] for x in rows1 if x["T"] >= 0.999 * x["rot_max"]])
        out["deg_else"] = mean([x["deg"] for x in rows1 if x["T"] < 0.999 * x["rot_max"]])
    return out

def main():
    run = sys.argv[1]
    for name in sorted(os.listdir(run)):
        p = os.path.join(run, name, "HalfSwordVR.log")
        if name.startswith("launch") or not os.path.isfile(p):
            continue
        o = one_case(p)
        print(name + " | " + " ".join(f"{k}={v:.3g}" if isinstance(v, float) else f"{k}={v}" for k, v in o.items()))

if __name__ == "__main__":
    main()
