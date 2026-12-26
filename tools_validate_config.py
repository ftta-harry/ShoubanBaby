import re
from pathlib import Path
p=Path(__file__).parent/'include'/'config.h'
vals={}
for line in p.read_text().splitlines():
    m=re.match(r'#define\s+(PIN_\w+)\s+(\d+)',line)
    if m: vals[m.group(1)]=int(m.group(2))
rev={}
for k,v in vals.items(): rev.setdefault(v,[]).append(k)
print('GPIO configuration')
for k,v in sorted(vals.items()): print(f'{k:18s} GPIO{v}')
conflicts={v:names for v,names in rev.items() if len(names)>1}
if conflicts:
    print('\nCONFLICTS')
    for v,names in conflicts.items(): print(v,names)
    raise SystemExit(1)
print('\nNo duplicate GPIO assignments in the proposed baseline.')
