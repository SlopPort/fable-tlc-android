"""Step 338: series of hits from the running game (live_combo.js) against the combo rule of the port (tables read from WalkActivity.java)."""
import json,re,collections
from pathlib import Path
R=Path(__file__).resolve().parents[2];src=(R/'android/src/org/slopport/fable/WalkActivity.java').read_text(encoding='utf-8')
num=lambda n:[float(x.rstrip('f')) for x in re.search(r'\b'+n+r'=\{([^}]*)\}',src).group(1).split(',')]
T,TIME,W,WS=map(num,('COMBO_TIER','COMBO_TIME','COMBO_WEIGHT','COMBO_WEIGHT_SLOW'));bad=collections.Counter();n=0;worst=0
for s in json.load(open(R/'build/live_combo.json')):
    last=prev=-1
    for t,a,b,c,timer in s:
        i=max(k for k in range(5) if T[k]<=max(1,int(b+1)));f=1 if t==last else 1.5
        if (last,t) in((0,4),(4,0)):f=2
        if (prev,last,t)==(3,2,3):f=2.5
        prev,last=last,t;w=0 if t in(5,7) else (WS if t in(9,10) else W)[i]
        e=abs(b+a*w*f-c);worst=max(worst,e);n+=1
        if e>1e-3 or timer!=int(TIME[i]*15):bad[(t,f,i,round((c-b)/a,4),w*f)]+=1
print(n,'hits, different',sum(bad.values()),'worst',worst)
for k,v in bad.most_common(12):print('type, factor, step, game, port',k,v)
print('PASS' if not bad else 'FAIL')
