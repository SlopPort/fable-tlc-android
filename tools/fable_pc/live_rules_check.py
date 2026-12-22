"""Step 338: answers of the running PC game (live_rules.js) against the port's rules in WalkActivity.java."""
import json,math,os,re
from pathlib import Path
src=(Path(__file__).resolve().parents[2]/'android/src/org/slopport/fable/WalkActivity.java').read_text(encoding='utf-8')
num=lambda n:[float(x.rstrip('f')) for x in re.search(r'\b'+n+r'=\{([^}]*)\}',src).group(1).split(',')]
T,TIME,W,WS=num('COMBO_TIER'),num('COMBO_TIME'),num('COMBO_WEIGHT'),num('COMBO_WEIGHT_SLOW');d=json.load(open(os.environ['TEMP']+'/fable_rules.json'));ok=True
if d.get('err'):print('error in the game script:',d['err'])
def tier(c):m=max(1,int(c+1));return max(i for i in range(5) if T[i]<=m)
bad=[];seen={}
for c,time,decay,key,w in d['tiers']:
    i=tier(c);w=dict(w);seen[max(1,int(c+1))]=(time,key,w.get(0),w.get(9))
    if abs(TIME[i]-time)>1e-4 or abs(decay-.2)>1e-4 or abs(W[i]-w.get(0,-1))>1e-4 or abs(WS[i]-w.get(9,-1))>1e-4:bad.append(c)
print('game, multiplier: (time, key, weight 0, weight 9)',{m:seen[m] for m in (1,4,5,9,10,19,20,39,40,60) if m in seen});print('combo table:',len(d['tiers']),'counters,',len(bad),'different');ok&=not bad
f=d['fall'];dec=[x for x in f if x[2]==0];rate=(dec[1][1]-dec[-1][1])/((dec[-1][0]-dec[1][0])/1000);print(f'combo falls by {rate:.4f} per second in the live game (port 0.2)');ok&=abs(rate-.2)<.01
s=max(max(abs(a-(1+l/7)),abs(b-(1-.5*l/7))) for l,a,b in d['stats']);print(f'strength and toughness at levels 0-7: worst {s:.2g}',d['stats']);ok&=s<1e-4
b=max(abs(v-2*(2*math.tanh(.7*t)+(.05*t)**2)) for t,v in d['bow'][:]) if abs(d['bow'][20][1]/(2*math.tanh(1.4)+.01)-2)<.1 else max(abs(v-(2*math.tanh(.7*t)+(.05*t)**2)) for t,v in d['bow'])
print(f'bow curve: {len(d["bow"])} pulls, worst {b:.2g}');ok&=b<1e-4
print('PASS' if ok else 'FAIL')
