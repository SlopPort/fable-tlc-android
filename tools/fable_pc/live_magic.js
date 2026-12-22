/* command for live_console.js: hooks the combat functions once and keeps S.log (read and cleared with "flog()") */
if(!S.hooked){S.hooked=1;
globalThis.pos=function(t){var c=comp(t,2);return [c.add(0xc).readFloat(),c.add(0x10).readFloat(),c.add(0x14).readFloat()];};
globalThis.fl=function(p){return +p.readFloat().toFixed(4);};
globalThis.flog=function(){var r=S.log.join('\n');S.log=[];return r;};
globalThis.who=function(t){return t.equals(S.hero)?'HERO':''+t;};
var L=function(x){if(S.log.length<3000)S.log.push(S.ticks+' '+x);};
Interceptor.attach(ptr(0x838bc0),{onEnter:function(){var e=this.context.esp;L('damage this='+this.context.ecx+' args '+[1,2,3,4,5,6].map(function(i){var p=e.add(4*i).readPointer();return p.equals(S.hero)?'HERO':''+p;}).join(' '));}});
Interceptor.attach(ptr(0x868ca0),{onEnter:function(){var e=this.context.esp;L('part obj='+this.context.ecx+' type '+e.add(4).readS32()+' amount '+fl(e.add(8))+' from '+e.readPointer());}});
Interceptor.attach(ptr(0x6a68f0),{onEnter:function(){var t=this.context.ecx,e=this.context.esp;var d=e.add(4).readFloat();if(Math.abs(d)<1e-4)return;L('health '+who(t)+' '+d.toFixed(5)+' hp '+fl(t.add(0xb0))+'/'+fl(t.add(0xb4))+' from '+e.readPointer());}});
Interceptor.attach(ptr(0x6d8790),{onEnter:function(){var e=this.context.esp;this.c=this.context.ecx;L('combo hit counter '+fl(this.c.add(0x30))+' args '+[1,2,3].map(function(i){return e.add(4*i).readS32()+'/'+fl(e.add(4*i));}).join(' '));},onLeave:function(){L('combo after '+fl(this.c.add(0x30))+' timer '+this.c.add(0x38).readS32());}});
Interceptor.attach(ptr(0x6d80e0),{onEnter:function(){this.c=this.context.ecx;this.b=fl(this.c.add(0x30));},onLeave:function(){L('hurt: combo '+this.b+' -> '+fl(this.c.add(0x30)));}});
}

/* step 338: gives the hero of the test world every ability and runs single spells; needs live_console.js. cast(id,0) = as with a tap, cast(id,1) = button held until S.hold; after "no answer" close the message box with a click. */
(function(){if(S.magic)return;S.magic=1;
if(!comp(S.hero,0x6f))new NativeFunction(ptr(0x4c9d60),'pointer',['pointer','pointer','int','int'],'thiscall')(S.hero,str("CTCInventoryAbilities"),0,0);
Interceptor.attach(ptr(0x6d8300),{onEnter:function(){var e=this.context.esp;S.log.push(S.ticks+" XP pool "+e.add(4).readS32()+" amount "+e.add(8).readS32());}});
Interceptor.attach(ptr(0x734c60),{onEnter:function(){this.h=this.context.ecx.equals(comp(S.hero,0x30))?this.context.esp.add(8).readPointer():null;},onLeave:function(){if(this.h)this.h.add(0x26).writeU8(1);}});
/* the cast asks here whether the button is still held (0x8edf3c, only with how=1); S.hold = last tick of holding */
Interceptor.attach(ptr(0x8edf3c),{onEnter:function(){this.context.eax=ptr(S.ticks<(S.hold||0)?1:0);}});
globalThis.slv=function(id,l){comp(S.hero,0x6f).add(0x160).readPointer().add(id*8).writeS32(l);};
globalThis.setlv=function(k,v){S.exp.add(0x24).readPointer().add(4*k).writeS32(v);};
globalThis.cast=function(id,how){var st=comp(S.hero,4);st.add(0x5c).writeS32(9000);st.add(0x58).writeS32(9000);new NativeFunction(ptr(0x5eea9b),'void',['pointer','int','int'],'thiscall')(comp(S.hero,0x6f),id,how|0);S.mana=9000-st.add(0x58).readS32();return S.mana;};
globalThis.foe=function(d){var c=comp(S.hero,2),p=pos(S.hero);S.bt=create("CREATURE_BANDIT_GRUNT",p[0]+d*c.add(0x5c).readFloat(),p[1]+d*c.add(0x60).readFloat(),p[2]+0.2).add(4).readPointer();return ''+S.bt;};
globalThis.spell=function(id,l,hold){slv(id,l);S.hold=S.ticks+(hold||0);S.log=[];S.p0=pos(S.hero);return ''+cast(id,hold?1:0);};
globalThis.rep=function(){var r={};S.log.forEach(function(l){var m=/part .*type (\d+) amount ([\d.]+) from (\S+)/.exec(l);if(m&&m[1]!=="0"&&m[1]!=="1"){var k="t"+m[1]+" "+m[2]+" @"+m[3];r[k]=(r[k]||0)+1;}m=/XP pool (\d) amount (\d+)/.exec(l);if(m){var q="xp"+m[1]+":"+m[2];r[q]=(r[q]||0)+1;}});return JSON.stringify(r);};
})();'magic ready'
