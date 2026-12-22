/* command for live_console.js: 60 random series of hits of every damage type through the game's own 0x6d8790, on its own hero; history cleared before each series */
(function(){var hit=new NativeFunction(ptr(0x6d8790),'void',['pointer','int','float','int'],'thiscall'),e=S.exp,seed=7,rnd=function(n){seed=(seed*1103515245+12345)%2147483648;return Math.floor(seed/65536)%n;},T=[0,4,2,3,5,6,7,8,9,10,1],res=[];
var keep=[e.add(0x30).readFloat(),e.add(0x34).readFloat(),e.add(0x38).readS32()];
for(var s=0;s<60;s++){var h=e.add(0x50).readPointer(),n=h.readPointer();while(!n.equals(h)){n.add(8).writeS32(-1);n.add(12).writeS32(0);n=n.readPointer();}
 e.add(0x30).writeFloat([0,3.2,8.5,18,30][s%5]);var r=[];for(var i=0;i<8;i++){var t=s%3===0?[0,4][rnd(2)]:s%3===1?[2,3][rnd(2)]:T[rnd(T.length)],a=(1+rnd(40))/4;var b=e.add(0x30).readFloat();hit(e,t,a,0);r.push([t,a,b,e.add(0x30).readFloat(),e.add(0x38).readS32()]);}res.push(r);}
e.add(0x30).writeFloat(keep[0]);e.add(0x34).writeFloat(keep[1]);e.add(0x38).writeS32(keep[2]);return JSON.stringify(res)})()
