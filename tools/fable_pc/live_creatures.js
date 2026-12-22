/* command for live_console.js: stat(def) creates one creature far from the hero and reads what its blow is made of: own damage 0x662190, multiplier CCreatureStatsDef +0x44 (0x838da8), health, and the damage 0x5daaa0 of every weapon it carries */
(function(){
var getDef=new NativeFunction(ptr(0x696130),'bool',['pointer','pointer'],'thiscall'),buf=Memory.alloc(8),fs=Memory.alloc(4),
 stub=Memory.alloc(Process.pageSize);Memory.protect(stub,Process.pageSize,'rwx');
/* float results: call through a stub that stores st0 */
function callF(fn,self){var w=new X86Writer(stub);w.putPushReg('ecx');w.putMovRegU32('ecx',ptr(self).toUInt32());w.putCallAddress(ptr(fn));w.putBytes([0xd9,0x1d]);w.putBytes(new Uint8Array(new Uint32Array([fs.toUInt32()]).buffer));w.putPopReg('ecx');w.putRet();w.flush();new NativeFunction(stub,'void',[])();return +fs.readFloat().toFixed(4);}
globalThis.stat=function(def){var p=pos(S.hero),r=create(def,p[0]+14,p[1]+9,p[2]+0.3),t=r.add(4).readPointer().add(0x10).readPointer().readPointer(),o=[];
 try{if(t.add(0xb0).readFloat()>1e6)throw 1;}catch(e){return def+' ? ';}
 buf.writePointer(NULL);var ok=getDef(t.add(0x70).readPointer(),buf),d=buf.readPointer();
 S.last=t;return def+' hp '+fl(t.add(0xb0))+' own '+callF(0x662190,t)+' mult '+(ok?fl(d.add(0x44)):'-')+' stats '+(ok?[0x28,0x2c,0x30,0x34,0x38,0x3c,0x40,0x48,0x4c].map(function(q){var v=d.add(q).readS32();return Math.abs(v)>1e6?fl(d.add(q)):v;}).join(','):'');};
return 'stat ready';})();

/* which multiplier the attack itself gives (virtual +0x140 of the action at thing +0x100, 0x838c9c) and the final damage of the blow, per creature made with near(def) */
(function(){if(S.ah)return 'ready';S.ah=1;S.names={};S.att={};
globalThis.near=function(def,d){var p=pos(S.hero),c=comp(S.hero,2);d=d||2;var r=create(def,p[0]+d*c.add(0x5c).readFloat(),p[1]+d*c.add(0x60).readFloat(),p[2]+0.3),t=r.add(4).readPointer().add(0x10).readPointer().readPointer();S.names[''+t]=def;return def+' '+t;};
Interceptor.attach(ptr(0x838ca6),{onEnter:function(){S.am=fl(this.context.esp.add(0x1c));S.aw=''+this.context.ebp;}});
Interceptor.attach(ptr(0x838e9d),{onEnter:function(){var e=this.context.esp,n=S.names[''+this.context.ebp];if(!n)return;var k=n+' ruch x'+S.am+' cios '+fl(e.add(4))+' typ '+e.readS32();S.att[k]=(S.att[k]||0)+1;}});
/* arrows and bolts: damage type 4 with the thing that was hit */
globalThis.kill=function(n){for(var t in S.names)try{if(!n||S.names[t]===n){ptr(t).add(0xb4).writeFloat(0.5);}}catch(e){}};return 'near ready';
})()
