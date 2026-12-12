#!/usr/bin/env python3
"""Privacy check: the public repo must not carry private research notes, their file paths, or
citations into them. Run on every push (CI) and before each commit (tools/hooks/pre-commit).

    python3 tools/check_private.py            # every tracked file
    python3 tools/check_private.py --staged   # only what is staged (pre-commit)
    python3 tools/check_private.py --text F   # a file of text, e.g. a commit message

The patterns are stored encoded so this file does not match itself. Any hit fails with the file,
line and matched text; describe the behaviour in your own words instead of citing the notes.
"""
import base64, re, subprocess, sys

_P = "ZGVjb21waWwKXGJkZWNvbXBcYgpoYWxmc3dvcmRkZWNvbXAKaW50ZXJuYWxzLW1hcApraXNtZXQtYW5hbHl6ZXIKKD88IVtcd10pdWJlcmdyYXBoClxiKD86dWd8dWYpID9AID9cZAooPzwhW1x3JV0pQCA/XGR7Myx9ClxiXHcrXC5jczpcZCsKXGJnaGlkcmFcYgpcYmV4dHJhY3RlZFstXFwvXQphZXNfa2V5ClxicGFrbGlzdFxiClxicmVwYWtcYgpcYmRpc2Fzc2VtYmw="
PATTERNS = re.compile("|".join(base64.b64decode(_P).decode().split("\n")), re.I)
SKIP = ("mod/third_party/",)


def tracked(staged):
    if staged:
        out = subprocess.run(["git", "diff", "--cached", "--name-only", "--diff-filter=ACMR", "-z"], capture_output=True, check=True).stdout
    else:
        out = subprocess.run(["git", "ls-files", "-z"], capture_output=True, check=True).stdout
    return [p.decode() for p in out.split(b"\0") if p]


def read(path, staged):
    if staged:
        return subprocess.run(["git", "show", ":" + path], capture_output=True).stdout
    try:
        with open(path, "rb") as f:
            return f.read()
    except OSError:
        return b""


def scan(name, data, hits):
    if b"\0" in data[:8000]:
        return
    for n, line in enumerate(data.decode("utf-8", "replace").splitlines(), 1):
        m = PATTERNS.search(line)
        if m:
            hits.append("%s:%d: %r" % (name, n, m.group(0)))


def main(argv):
    hits = []
    if argv[:1] == ["--text"]:
        for f in argv[1:]:
            scan(f, read(f, False), hits)
    else:
        staged = "--staged" in argv
        for p in tracked(staged):
            if p.startswith(SKIP):
                continue
            if PATTERNS.search(p):
                hits.append("%s: file name" % p)
            scan(p, read(p, staged), hits)
    for h in hits:
        print(h)
    if hits:
        print("privacy check: %d hit(s). Remove the citation or reword it; see tools/check_private.py." % len(hits))
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
