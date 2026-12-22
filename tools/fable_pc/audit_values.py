"""Audit: level tables of the port against the definitions in game.bin. A table passes when its numbers stand in a row in the payload."""
import sys,struct
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parent))
from defraw import raw,idx
def rows(b):
    o=[]
    for s in range(4):
        for f in('<i','<f'):o.append((s,f,[round(struct.unpack_from(f,b,i)[0],4) for i in range(s,len(b)-3,4)]))
    return o
def has(b,v):
    n=len(v);a=[round(float(x),4) for x in v]
    for s in range(len(b)-4*n+1):
        for f in('<%di'%n,'<%df'%n):
            if all(abs(x-y)<=1e-4*max(1,abs(y)) for x,y in zip(struct.unpack_from(f,b,s),a)):return True
    return False
CLAIMS=[
('SPECIAL_ABILITIES_MULTI_ARROW','arrows',(12,16,24,28)),('SPECIAL_ABILITIES_MULTI_ARROW','per shot',(3,4,6,7)),('SPECIAL_ABILITIES_MULTI_ARROW','factor',(.5,.5,.45,.5)),
('SPECIAL_ABILITIES_BULLET_TIME','seconds',(10,14,18,22)),('SPECIAL_ABILITIES_BULLET_TIME','divisor',(2,3,3,4)),
('SPECIAL_ABILITIES_MULTI_STRIKE','hits',(2,3,4,5)),('SPECIAL_ABILITIES_MULTI_STRIKE','interval',(.5,.4,.35,.3)),('SPECIAL_ABILITIES_MULTI_STRIKE','factor',(.75,.67,.69,.7)),
('SPECIAL_ABILITIES_BATTLE_CHARGE','length',(7,8,9,10)),('SPECIAL_ABILITIES_BATTLE_CHARGE','damage',(10,17,30,50)),('SPECIAL_ABILITIES_BATTLE_CHARGE','radius',(3,4,5,6)),('SPECIAL_ABILITIES_BATTLE_CHARGE','enemies',(2,3,4,5)),
('SPECIAL_ABILITIES_ASSASSIN_RUSH','length',(4,5.5,7,8)),
('SPECIAL_ABILITIES_DIVINE_WRATH','mana/s',(180,220,300,350)),('SPECIAL_ABILITIES_DIVINE_WRATH','seconds',(5,5.5,6,6.5)),('SPECIAL_ABILITIES_DIVINE_WRATH','damage',(1,2,2,3)),
('SPECIAL_ABILITIES_TURNCOAT_SPELL','mana/s',(160,200,240,280)),('SPECIAL_ABILITIES_TURNCOAT_SPELL','points/s',(8,16,32,64)),('SPECIAL_ABILITIES_TURNCOAT_SPELL','range',(7,8,9,10)),('SPECIAL_ABILITIES_TURNCOAT_SPELL','seconds',(18,28,42,58)),('SPECIAL_ABILITIES_TURNCOAT_SPELL','xp',(1,.8,.6,.4)),
('SPECIAL_ABILITIES_GHOST_SWORD','swords',(1,2,3,4)),('SPECIAL_ABILITIES_GHOST_SWORD','seconds',(30,35,40,45)),
('SPECIAL_ABILITIES_SUMMON_SPELL','seconds',(25,40,60,90)),
(7353,'push radius',(5,8,10,12)),(7353,'push solid',(3,6,10,16)),(7357,'drain damage',(2,4,6,8)),(7357,'drain splash',(0,2,3,4)),
(7351,'berserk seconds',(15,18,23,30)),(7351,'berserk out',(1.25,1.5,2,2.5)),(7351,'berserk in',(1.25,1.5,1.75,2)),
]
def name(n):
    if isinstance(n,int):return n
    c=[k for k in idx if k.startswith(n)];return sorted(c,key=len)
if __name__=='__main__':
    bad=0
    for d,w,v in CLAIMS:
        ks=[d] if isinstance(d,int) else name(d);hit=[k for k in ks if has(raw(k),v)]
        if not hit:bad+=1
        print('ok  ' if hit else 'DIFF',d,w,v,'' if hit else 'candidates %s'%ks[:3])
    print('diff',bad,'of',len(CLAIMS))
    for s,n in(('BANDIT_GRUNT_ATTACK_STYLE1',1),('BANDIT_GRUNT_ATTACK_STYLE2',2),('BANDIT_GRUNT_ATTACK_STYLE3',3)):
        b=raw(s);c=struct.unpack_from('<H',b,3)[0]
        for i in range(c):
            t=b[5+12*i:9+12*i].hex();r=raw(struct.unpack_from('<I',b,9+12*i)[0]);j=r.find(bytes.fromhex('3d03cf10'))
            print(s,t,'chance',struct.unpack_from('<I',r,j+4)[0],'window/pause/angle',[round(x,2) for x in struct.unpack_from('<3f' if len(r)-j>=20 else '<2f',r,j+8)])
