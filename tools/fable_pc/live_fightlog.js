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
'hooked'
