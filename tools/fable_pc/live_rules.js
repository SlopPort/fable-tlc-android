// Step 338: asks the running game's own functions (on its own thread, with its own hero and definitions); result in %TEMP%\fable_rules.json for live_rules_check.py.
// Tables are asked on a private COPY of CTCHeroExperience. The only change in the game: the combo counter is set once to 25 to watch it run down; it is not saved.
var f=new File('C:\\Users\\USER\\AppData\\Local\\Temp\\fable_rules.json','w');
var tier=new NativeFunction(ptr(0x6d72d0),'pointer',['pointer'],'thiscall');
// float results: Frida 17 does not give st0 back here, so a stub stores it: push args; mov ecx; call; fstp [res]; ret
var res=Memory.alloc(16),code=Memory.alloc(Process.pageSize);Memory.protect(code,Process.pageSize,'rwx');
function callF(fn,ecx,args){var p=code,w=function(b){p.writeByteArray(b);p=p.add(b.length);},d=function(v){p.writeU32(v>>>0);p=p.add(4);};
 args.slice().reverse().forEach(function(a){w([0x68]);d(a);});w([0xb9]);d(ecx.toUInt32());w([0xe8]);d(fn-(p.toUInt32()+4));w([0xd9,0x1d]);d(res.toUInt32());w([0xc3]);new NativeFunction(code,'void',[])();return res.readFloat();}
var tmp=Memory.alloc(4);function bits(x){tmp.writeFloat(x);return tmp.readU32();}
var done=false,fall=[],out={};
function node(m,key){var r=null;(function go(n,d){if(n.isNull()||n.equals(m)||d>20)return;go(n.add(8).readPointer(),d+1);if(r)r.push([n.add(0x10).readS32(),+n.add(0x14).readFloat().toFixed(5)]);go(n.add(0xc).readPointer(),d+1);}).call(null,(r=[],m.add(4).readPointer()),0);return r;}
Interceptor.attach(ptr(0x6d8580),{onEnter:function(){
 var c=this.context.ecx;this.c=c;if(done)return;done=true;
 try{
  var cp=Memory.alloc(0x100);cp.writeByteArray(c.readByteArray(0x80));
  out.unit=c.add(0x54).readPointer().add(0x64).readFloat();out.rate=ptr(0x1375550).readS32();
  out.tiers=[];for(var i=0;i<=240;i++){cp.add(0x30).writeFloat(i/4);var t=tier(cp);out.tiers.push([i/4,t.add(0xc).readFloat(),t.add(0x10).readFloat(),t.sub(4).readS32(),node(t.readPointer())]);}
  var lv=c.add(0x24).readPointer(),n=c.add(0x28).readPointer().sub(lv).toInt32(),pl=Memory.alloc(n+16);cp.add(0x24).writePointer(pl);cp.add(0x28).writePointer(pl.add(n));
  var d=c.add(0x58).readPointer();out.stats=[];
  for(var l=0;l<8;l++){for(var k=0;k<n/4;k++)pl.add(k*4).writeS32(l);var g=function(o){var w=callF(0x851bd0,d.add(o+8),[cp.toUInt32()]),hi=d.add(o).readFloat(),lo=d.add(o+4).readFloat();return (hi-lo)*w+lo;};out.stats.push([l,g(0xa8),g(0xbc)]);}
  var D=Memory.alloc(0x100),T=Memory.alloc(0x100);D.add(4).writeU32(100000);[1,0,0.7,2,0.05,1].forEach(function(x,i){D.add(0x84+i*4).writeFloat(x);});out.bow=[];for(var i=0;i<=40;i++)out.bow.push([i/10,callF(0x789ce0,T,[D.toUInt32(),bits(i/10)])]);
 }catch(e){out.err=''+e+' '+e.stack;}
 c.add(0x30).writeFloat(25*out.unit);c.add(0x38).writeS32(8);
},onLeave:function(){if(this.c&&fall.length<400){fall.push([Date.now(),this.c.add(0x30).readFloat(),this.c.add(0x38).readS32()]);if(fall.length===400){out.fall=fall;f.write(JSON.stringify(out));f.flush();this.c.add(0x30).writeFloat(0);send({saved:1,err:out.err||null});}}}});
