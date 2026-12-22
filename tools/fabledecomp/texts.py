import sys,re
from pathlib import Path
# lists text entries whose name matches the regexp: python tools/fabledecomp/texts.py <text.big> <regexp>
b=Path(sys.argv[1]).read_bytes()
for m in re.finditer(sys.argv[2].encode(),b):
    print(m.group().decode("latin1"))
