"""Audit: fight ranges of the port (FOE_NEAR / FOE_MID / FOE_LONG) against the attack styles in game.bin and the range test 0x6e99b0.
near and middle = style + body radius of the target, long = style + 0.6 + radius; hero radius = half of CPhysicsDef +0x28."""
import re,struct,sys
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parent))
from disfn import img,base
from defraw import raw
f32=lambda b,i:struct.unpack('<f',b[i:i+4])[0]
add=f32(img,0x1261d68-base);half=f32(img,0x122f59c-base)
h=raw('CREATURE_HERO');r=None
for i in range(h[3]):
    q=raw(struct.unpack_from('<II',h,5+12*i)[1]);j=q[:12].find(bytes.fromhex('6de272e8'))
    if j>=0:r=f32(q,j+4)*half
print('hero radius',r,'long + %.1f'%add)
S=['BANDIT_GRUNT_ATTACK_STYLE1','BANDIT_GRUNT_ATTACK_STYLE2','BANDIT_GRUNT_ATTACK_STYLE3','BANDIT_ARCHER_ATTACK_STYLE','HOBBE_GRUNT_ATTACK_STYLE_BASIC']
T=dict(NEAR='85b31059',MID='232e7fd3',LONG='7185f888')
src=(Path(__file__).resolve().parents[2]/'android/src/org/slopport/fable/WalkActivity.java').read_text(encoding='utf-8')
for k,t in T.items():
    want=[round(f32(b,b.find(bytes.fromhex(t))+4)+r+(add if k=='LONG' else 0),2) for b in map(raw,S)]
    have=[float(v.strip().rstrip('f')) for v in re.search('FOE_'+k+r'=\{([^}]*)\}',src)[1].split(',')]
    print('ok  ' if want==have else 'DIFF',k,'game',want,'port',have)
