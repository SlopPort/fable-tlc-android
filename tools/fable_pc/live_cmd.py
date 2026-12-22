"""Sends one command (argument or file @name) to live_console.js in the running game and prints the answer."""
import os,sys,time
T=os.environ['TEMP'];c=sys.argv[1];c=open(c[1:],encoding='utf-8').read() if c[0]=='@' else c
o=T+'/fable_out.txt'
if os.path.exists(o):os.remove(o)
open(T+'/fable_cmd.js','w',encoding='utf-8').write(f'/*{time.time()}*/ {c}\n//END')
for i in range(80):
    time.sleep(.1)
    try:s=open(o,encoding='utf-8',errors='replace').read()
    except OSError:continue
    if '#END' in s:print(s.split('\n#END')[0]);break
else:print('no answer')
