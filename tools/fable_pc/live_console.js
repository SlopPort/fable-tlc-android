// Runs %TEMP%\fable_cmd.js inside the game's own thread (hero tick 0x6d8580) and writes the answer to %TEMP%\fable_out.txt. Send a command with live_cmd.py.
// Only for a game started for tests: commands change the running world. The autosave is kept in build/pc-save-backup-*.
var TMPDIR='C:\\Users\\USER\\AppData\\Local\\Temp\\',U=Memory.alloc(4),last='';
var S={hero:null,exp:null,ticks:0,log:[]};
function iface(){return ptr(0x143e8f8).readPointer();}
function m(off,ret,args){return new NativeFunction(iface().readPointer().add(off).readPointer(),ret,['pointer'].concat(args),'thiscall');}
var strNew=new NativeFunction(ptr(0x99ebf0),'pointer',['pointer','pointer','int'],'thiscall');
function str(x){var p=Memory.alloc(16);strNew(p,Memory.allocAnsiString(x),-1);return p;}
function comp(thing,id){/* sorted {id,ptr} vector at +0x44 */var a=thing.add(0x48-4),b=a.readPointer(),e=a.add(4).readPointer();for(;b.compare(e)<0;b=b.add(8))if(b.readS32()===id)return b.add(4).readPointer();return null;}
function comps(thing){var a=thing.add(0x44),b=a.readPointer(),e=a.add(4).readPointer(),r=[];for(;b.compare(e)<0;b=b.add(8))r.push(b.readS32().toString(16));return r;}
function create(def,x,y,z){var out=Memory.alloc(16),v=Memory.alloc(12);v.writeFloat(x);v.add(4).writeFloat(y);v.add(8).writeFloat(z);var n=str('');m(0x16c,'pointer',['pointer','pointer','pointer','pointer','int'])(iface(),out,str(def),v,n,0);return out;}
function give(obj,n){m(0x1e4,'void',['pointer','int','int'])(iface(),str(obj),n,0);}
function out(x){var f=new File(TMPDIR+'fable_out.txt','w');f.write(x+'\n#END');f.flush();f.close();}
Interceptor.attach(ptr(0x6d8580),{onEnter:function(){S.exp=this.context.ecx;S.ticks++;if(S.ticks%3)return;var c;try{c=File.readAllText(TMPDIR+'fable_cmd.js');}catch(e){return;}if(!c||c===last||c.indexOf('//END')<0)return;last=c;var r;try{r=(0,eval)(c);}catch(e){r='ERR '+e+' '+e.stack;}out(typeof r==='string'?r:JSON.stringify(r));}});
send('console ready');
