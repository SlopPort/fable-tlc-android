// Dumps the live CTCHeroExperience component: levels, XP, combat definition, level tables.
var B=Process.getModuleByName('Fable.exe').base, VT=B.add(0x125f6c4-0x400000);
var pat=[0,1,2,3].map(function(i){return ('0'+((VT.toUInt32()>>>(8*i))&255).toString(16)).slice(-2);}).join(' ');
function fl(p){return +p.readFloat().toFixed(4);}
function vec(p,n,f){var a=p.readPointer(),b=p.add(4).readPointer(),r=[];for(;a.compare(b)<0&&r.length<60;a=a.add(n))r.push(f(a));return r;}
function tree(head,f){var r=[];(function w(n,d){if(n.isNull()||n.equals(head)||d>20||r.length>60)return;w(n.add(8).readPointer(),d+1);r.push([n.add(16).readS32(),f(n.add(20))]);w(n.add(12).readPointer(),d+1);})(head.add(4).readPointer(),0);return r;}
function I(p){return p.readS32();}
Process.enumerateRanges('rw-').forEach(function(r){ if(r.size>0x10000000)return; try{Memory.scanSync(r.base,r.size,pat).forEach(function(m){
 var c=m.address,o={comp:c}; try{
  o.lifetime=c.add(0x10).readS32(); var e=c.add(0x54).readPointer(); o.levelAt=vec(e.add(0x28),4,I); o.pool=c.add(0x14).readS32(); o.xp=vec(c.add(0x18),4,I); o.levels=vec(c.add(0x24),4,I); o.counter=fl(c.add(0x30)); o.enabled=c.add(0x3c).readU8();
  var d=c.add(0x58).readPointer(); if(!d.isNull()) o.combat={dmgMax:fl(d.add(0xa8)),dmgMin:fl(d.add(0xac)),w:tree(d.add(0xb0).readPointer(),fl),takenMax:fl(d.add(0xbc)),takenMin:fl(d.add(0xc0)),w2:tree(d.add(0xc4).readPointer(),fl)};
  var s=c.add(0x5c).readPointer(); o.stats=vec(s.add(0xfc),0x50,function(p){return {kind:I(p.add(0x3c)),cost:vec(p.add(0x40),0x48,function(q){return I(q.add(0x3c));})};});
  o.health=vec(s.add(0x108),4,fl); o.stamina=vec(s.add(0x114),4,I); o.t120=vec(s.add(0x120),4,fl); o.t12c=vec(s.add(0x12c),4,fl);
  o.hp=[fl(c.add(4).readPointer().add(0xb0)),fl(c.add(4).readPointer().add(0xb4))];
 }catch(e){o.err=''+e;} send(o);});}catch(e){} });
send('done');
