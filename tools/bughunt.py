"""Step 438 bug hunt: groups W/E lines and exceptions from test logs (docs/evidence/<dir>/log_*.txt).
Numbers, ids and coordinates are masked so one bug = one row. Usage: python tools/bughunt.py <evidence dir>... [--top N]"""
import sys,re,glob,collections
args=[a for a in sys.argv[1:] if not a.startswith("--")];top=int(sys.argv[sys.argv.index("--top")+1]) if "--top" in sys.argv else 40
if "--top" in sys.argv: args.remove(str(top))
C=collections.Counter();EX={};WHERE=collections.defaultdict(set)
GAP=re.compile(r"unresolved|unhandled=\[[^\]]|failed|missing|not found| null$|skipped cmd|no clip|unknown")
pid=re.compile(r"\((\s*\d+)\)")
for d in args:
    for f in glob.glob(d+"/log_*.txt"):
        st=f.split("log_")[-1][:-4]
        for l in open(f,encoding="utf-8",errors="replace"):
            m=re.match(r"\S+ \S+ ([WEF])/([^(]+)\(\s*\d+\): (.*)",l) or re.match(r"\S+ \S+\s+\d+\s+\d+ ([WEF]) ([^:]+): (.*)",l)
            if not m:
                m2=re.match(r"\S+ \S+ I/(SlopPort\w*)\(\s*\d+\): (.*)",l)
                if m2 and GAP.search(m2.group(2)):m=m2;lv="I";tag,msg=m2.groups()
                else:continue
            else:lv,tag,msg=m.groups()
            tag=tag.strip()
            if not tag.startswith("SlopPort") and "Exception" not in msg and tag not in("AndroidRuntime","libc","DEBUG","AudioTrack","OpenGLRenderer","Adreno"):continue
            k=re.sub(r"tried=\[.*","tried=[..]",re.sub(r"-?\d+(\.\d+)?(e-?\d+)?","#",msg))[:150];k=lv+" "+tag+": "+k
            C[k]+=1;EX.setdefault(k,msg[:220]);WHERE[k].add(st)
for k,n in C.most_common(top):print("%6d  %s\n        e.g. %s\n        in %s"%(n,k,EX[k],",".join(sorted(WHERE[k]))[:150]))
print("kinds:",len(C),"lines:",sum(C.values()))
