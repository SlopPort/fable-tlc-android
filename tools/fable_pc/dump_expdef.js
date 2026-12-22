// Finds live CHeroExperienceDef objects and dumps the combat-multiplier tables.
var B=Process.getModuleByName('Fable.exe').base, VT=B.add(0x124390c-0x400000);
var pat=[0,1,2,3].map(function(i){return ('0'+((VT.toUInt32()>>>(8*i))&255).toString(16)).slice(-2);}).join(' ');
function fl(p){return +p.readFloat().toFixed(4);}
function vec(p,n,f){var a=p.readPointer(),b=p.add(4).readPointer(),r=[];for(;a.compare(b)<0&&r.length<40;a=a.add(n))r.push(f(a));return r;}
function tree(head,f){var r=[];(function w(n,d){if(n.isNull()||n.equals(head)||d>20||r.length>60)return;w(n.add(8).readPointer(),d+1);r.push([n.add(16).readS32(),f(n.add(20))]);w(n.add(12).readPointer(),d+1);})(head.add(4).readPointer(),0);return r;}
Process.enumerateRanges('rw-').forEach(function(r){ if(r.size>0x10000000)return; try{Memory.scanSync(r.base,r.size,pat).forEach(function(m){
 var d=m.address,o={def:d}; try{
  o.thresholds=vec(d.add(0x40),4,function(p){return [p.readS32(),fl(p)];});
  o.f50=[]; for(var i=0x3c;i<0xfc;i+=4) o.f50.push(i.toString(16)+':'+fl(d.add(i))+'/'+d.add(i).readS32());
  o.levels=tree(d.add(0x58).readPointer(),function(v){return {time:fl(v.add(12)),raw:fl(v.add(8)),w:tree(v.readPointer(),fl)};});
  o.combos=vec(d.add(0xa8),16,function(p){return {mult:fl(p.add(12)),seq:[p.readS32(),p.add(4).readS32(),p.add(8).readS32()],els:vec(p,8,function(q){return [q.readS32(),fl(q.add(4))];})};});
 }catch(e){o.err=''+e;} send(o);});}catch(e){} });
send('done');
