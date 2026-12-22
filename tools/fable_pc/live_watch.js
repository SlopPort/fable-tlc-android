/* command for live_console.js, after live_magic.js: S.ev = when components of the hero appear and go, and when each ability's creatures strike; keeps health and mana full */
(function(){if(S.wt)return 'watching';S.wt=1;S.ev=[];S.had={};S.hits={};
Interceptor.attach(ptr(0x6d8580),{onEnter:function(){if(!S.hero)return;var now={};comps(S.hero).forEach(function(c){now[c]=1;});for(var c in now)if(!S.had[c])S.ev.push(S.ticks+' +'+c);for(c in S.had)if(!now[c])S.ev.push(S.ticks+' -'+c);S.had=now;
 S.hero.add(0xb0).writeFloat(300);S.hero.add(0xb4).writeFloat(290);}});
/* damage function: attacker and victim of every blow */
Interceptor.attach(ptr(0x838bc0),{onEnter:function(){var e=this.context.esp;S.bl=S.bl||[];if(S.bl.length<2000)S.bl.push(S.ticks+' '+this.context.ecx+' '+[1,2,3,4].map(function(i){return e.add(4*i).readPointer();}).join(' '));}});
/* price of the next level: 0x5ee77c(id, levels ahead, with morality) */
globalThis.price=function(id,l,mo){slv(id,0);return new NativeFunction(ptr(0x5ee77c),'int',['pointer','int','int','int'],'thiscall')(comp(S.hero,0x6f),id,l,mo?1:0);};
/* the int and float lists of the ability's definition */
globalThis.lists=function(id){var d=comp(S.hero,0x6f).add(0x160).readPointer().add(id*8+4).readPointer(),r=[];if(d.isNull())return 'none';for(var o=0x40;o<0x100;o+=4){try{var b=d.add(o).readPointer(),e=d.add(o+4).readPointer(),n=e.sub(b).toInt32();if(b.compare(ptr(0x10000))>0&&n>=4&&n<=32&&n%4===0){var v=[];for(var i=0;i<n;i+=4)v.push(b.add(i).readS32());r.push(o.toString(16)+':'+v.map(function(x){return Math.abs(x)>1e7?'f'+(+(new Float32Array(new Int32Array([x]).buffer)[0]).toFixed(3)):x;}).join('/'));}}catch(x){}}return r.join(' ');};
return 'watch ready';})()
