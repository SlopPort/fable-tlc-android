"""Step 338: real calls of the running PC game (live_capture.js) against the port's formulas (build/samplevec.exe = native/anim.hpp). python live_compare.py [file]"""
import collections,json,math,os,struct,subprocess,sys
from pathlib import Path
root=Path(__file__).resolve().parents[2];path=sys.argv[1] if len(sys.argv)>1 else os.environ['TEMP']+'/fable_live.jsonl'
F=lambda u:struct.unpack('<f',struct.pack('<I',u))[0]
rows=[]
for l in open(path):
    try:rows.append(json.loads(l))
    except ValueError:pass # last line still being written
key=[r for r in rows if r['k']=='key'];tm=[r for r in rows if r['k']=='time'];inp=[]
for r in key:
    q=[[F(x) for x in k] for k in r['q']] if r['q'] else [[0,0,0,1]]*2
    s=F(r['s']);p=[[x*s for x in k] for k in r['p']] if r['p'] else [[0,0,0]]*2
    inp.append(' '.join('%.9g'%x for x in [*q[0],*q[1],*p[0],*p[1],F(r['kb'])]))
out=subprocess.run([str(root/'build/samplevec.exe')],input='\n'.join(inp),capture_output=True,text=True,check=True).stdout.split('\n')
wr=wp=0;slerp=moving=bad=0
for r,l in zip(key,out):
    m=[float(x) for x in l.split()];o=[F(x) for x in r['o']];c=abs(sum(a*b for a,b in zip(o[:4],m)))/math.sqrt(sum(x*x for x in o[:4])*sum(x*x for x in m[:4]))
    # small angles from the difference: acos near 1 only shows rounding
    sg=1 if sum(a*b for a,b in zip(o[:4],m))>=0 else -1;a=math.degrees(2*math.sqrt(sum((x-sg*y)**2 for x,y in zip(o[:4],m))));d=max(abs(x-y) for x,y in zip(o[4:7],m[4:7]))
    bad+=a>0.05 or d>0.001;wr=max(wr,a);wp=max(wp,d);moving+=bool(r['q']) and r['q'][0]!=r['q'][1]
    if r['q']:
        dt=abs(sum(F(x)*F(y) for x,y in zip(*r['q'])));slerp+=1-dt>0.05
print(f'live sampling: {len(key)} calls, {moving} between different keys, {slerp} by slerp, flags {dict(collections.Counter(r["fl"] for r in key))}; worst {wr:.5f} deg, {wp:.6f} cm, over the limit {bad}')
tb=0
for r in tm:
    e=math.fmod(F(r['s'])*F(r['fps']),r['n']);d=abs(r['key']+F(r['fr'])-e);tb+=min(d,r['n']-d)>1e-3 or r['key']>=r['n']
print(f'live time to key: {len(tm)} calls, rates {sorted({round(F(r["fps"]),2) for r in tm})[:12]}, different {tb}')
print('PASS' if key and tm and not bad and not tb else 'FAIL')
