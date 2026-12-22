// Step 338: records real calls of the running game for tools/fable_pc/live_compare.py (reads only, changes no game data).
// 0xa4c1f0(out, frame, fraction), ecx = track: +8 frames, +0xb flags (bits 0-1 rotation, 2-3 position: 2 = many keys, 1 bit more = palette), +0xc scale, +0x14/+0x20 keys, +0x24/+0x28 palettes
var f=new File('C:\\Users\\USER\\AppData\\Local\\Temp\\fable_live.jsonl','w'),N={key:0,time:0},c1=0,c2=0;
function put(k,o){N[k]++;o.k=k;f.write(JSON.stringify(o)+'\n');}
Interceptor.attach(ptr(0xa4c1f0),{onEnter:function(a){this.o=null;if(N.key>=12000||(c1++%61))return;try{
  var t=this.context.ecx,n=t.add(8).readU16(),fl=t.add(0xb).readU8(),fr=a[1].toUInt32(),g=fr+1<n?fr+1:0,rf=fl&3,pf=(fl>>2)&3,r={n:n,fr:fr,fl:fl,kb:a[2].toUInt32(),s:t.add(0xc).readU32(),q:null,p:null};
  var ix=function(flag,pal,x){return flag===3?t.add(pal).readPointer().add(x).readU8():flag===2?x:0;};
  if(rf){var b=t.add(0x14).readPointer();r.q=[ix(rf,0x24,fr),ix(rf,0x24,g)].map(function(i){return [0,4,8,12].map(function(o){return b.add(i*16+o).readU32();});});}
  if(pf){var e=t.add(0x20).readPointer();r.p=[ix(pf,0x28,fr),ix(pf,0x28,g)].map(function(i){return [0,2,4].map(function(o){return e.add(i*6+o).readS16();});});}
  this.r=r;this.o=a[0];}catch(x){N.err=(N.err||0)+1;N.msg=''+x;}},
 onLeave:function(){if(!this.o)return;var o=this.o;this.r.o=[0,4,8,12,16,20,24].map(function(i){return o.add(i).readU32();});put('key',this.r);}});
Interceptor.attach(ptr(0xa52650),{onEnter:function(a){this.o=null;if(N.time>=6000||(c2++%31))return;var c=this.context.ecx;this.d={s:a[0].toUInt32(),fps:c.add(0x50).readU32(),n:c.add(0x54).readU32()};this.o=a[1];this.p=a[2];},
 onLeave:function(){if(!this.o)return;this.d.key=this.o.readU32();this.d.fr=this.p.readU32();put('time',this.d);}});
setInterval(function(){f.flush();send(N);},20000);
