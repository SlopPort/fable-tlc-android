// Step 338: 0x6d73d0(multiplier) on a private copy of the hero's CTCHeroExperience: where the combo goes when the hero is hurt; for a whole counter and one with a fraction.
var start=new NativeFunction(ptr(0x6d73d0),'int',['pointer','int'],'thiscall'),done=false;
Interceptor.attach(ptr(0x6d8580),{onEnter:function(){if(done)return;done=true;try{var c=this.context.ecx,cp=Memory.alloc(0x100),r=[];cp.writeByteArray(c.readByteArray(0x80));[0,0.5].forEach(function(x){for(var m=1;m<=45;m++){cp.add(0x30).writeFloat(m-1+x);r.push([m,x,start(cp,m)]);}});
 var a=c.add(0x54).readPointer(),v=[];for(var p=a.add(0x40).readPointer(),e=a.add(0x44).readPointer();p.compare(e)<0;p=p.add(4))v.push(p.readS32());send({hurt:r,steps:v});}catch(e){send(''+e);}}});
