"""Step 438: android/assets/anim_actions.txt - every creature appearance (CAppearanceDef.Animation = CAnimationSet) maps an action name (its names.bin hash) to clips. Line: DEF<TAB>ACTION<TAB>clip[,clip...]. Used by cutscene PlayAnimation (ST_WALK, SCRIPT_SHOUT, TURNING_C180...).
The port drives all melee creatures with the bandit AI and bandit clip names; the creature's own clip is the one stored under the same key.
Run from SlopPort/: python tools/fabledecomp/make_creature_clips_java.py"""
import struct,re,sys,pathlib
sys.path.insert(0,".")
exec(open("C:/Users/USER/AppData/Local/Temp/fdd/who.py").read().split("ids={")[0])
from tools.make_mesh_manifest import entries
I={r['id']:r['name'] for r in entries(pathlib.Path("../data/graphics/graphics.big"))}
def aset(k):
    p=payload(data,D[k]["global_index"])[0]
    for j in range(len(p)-3):
        r=struct.unpack_from("<I",p,j)[0]
        if 8000<r<16000:
            try:q=payload(data,r)[0]
            except Exception:continue
            o=q.find(tag("Animation"))
            if o<0:continue
            e=q.find(tag("DefaultFlags"),o);e=len(q) if e<0 else e;out={};o+=8
            while o+12<=e: # entries: key, clip id, 3 more words and a list of variable length; the clip id is always a known ANIM_ entry
                h,a=struct.unpack_from("<II",q,o)
                if str(I.get(a,"")).startswith("ANIM_") and h>0xffff:out.setdefault(h,[]).append(I[a]);o+=8 # a key may hold several clips (variants)
                else:o+=4
            return out
import collections
n=open("../data/CompiledDefs/names.bin","rb").read()
H={}
for m in re.finditer(rb"([A-Za-z][A-Za-z0-9_\-\. ]{2,80})\x00",n):
    i=m.start()
    if i>=4:H[struct.unpack_from("<I",n,i-4)[0]]=m.group(1).decode()
print(collections.Counter(v["class"] for v in D.values()).most_common(12))
# Unique sets once ("#S n" then ACTION<TAB>clip), then "@DEF<TAB>n". Several variants: HEURISTIC pick = no mood/state word, then the set's dominant species prefix, then no mood/state word (DRUNK, FEAR, HOSTAGE, CRATE...), has the last word of the action (WALK), then fewest '_' parts, then data order.
sets={};defs=[];body=[]
for k,v in sorted(D.items()):
    if v["class"]!="CREATURE":continue
    try:s=aset(k) or {}
    except Exception:continue
    MOOD={"DRUNK","DRUNKEN","SNEAK","CREEP","FEAR","SCARED","HOSTAGE","CRATE","JUG","CROSSBOW","HIT","KNOCK","KNOCKDOWN","SEATED","SAT","CAGE","DAZED","HOMICIDAL","OUTRAGED","ANGRY","SAD","FORCEPUSH","EPIC","FLOOR","ATTRACTED","COMBAT","UNCONSCIOUS","AWE","CONVERSATION","BREATHE_WITH"}
    import collections
    dom=collections.Counter(x.split("_")[1] for c in s.values() for x in c).most_common(1)[0][0] if s else ""  # step 438: the set's own species prefix (RIVAL_HERO beats a borrowed BANDIT_IDLE)
    pick=lambda a,c:min(c,key=lambda x:(bool(MOOD&set(x.split("_"))),x.split("_")[1]!=dom,a.split("_")[-1] not in x.split("_"),x.count("_")))
    rows=tuple(sorted((H[h],pick(H[h],c)) for h,c in s.items() if h in H))
    if not rows:continue
    if rows not in sets:
        sets[rows]=len(sets);body.append("#S %d"%sets[rows]);body+=["%s\t%s"%r for r in rows]
    defs.append("@%s\t%d"%(k,sets[rows]))
pathlib.Path("android/assets").mkdir(exist_ok=True)
open("android/assets/anim_actions.txt","w",encoding="utf-8",newline="\n").write("\n".join(body+defs)+"\n")
print(len(sets),"sets",len(defs),"creatures")
