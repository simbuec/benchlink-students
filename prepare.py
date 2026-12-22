"""Install one foundation example in a dedicated CubeMX project copy."""
from pathlib import Path
import argparse,zipfile,time
p=argparse.ArgumentParser(description=__doc__)
p.add_argument('lesson',type=int,choices=range(1,25))
p.add_argument('project',type=Path)
p.add_argument('--apply',action='store_true')
a=p.parse_args()
root=a.project.resolve()
d=Path(__file__).parent/'Lessons'/f'{a.lesson:02}'
ioc=list(root.glob('*.ioc'))
if len(ioc)!=1 or b'F446RE' not in ioc[0].read_bytes().upper():raise SystemExit('Select a generated F446RE project folder')
if list(root.rglob('benchlink.c')):raise SystemExit('Use a separate project without the integrated library.')
files={}
for f in d.glob('*.[ch]'):
 dest=root/'Core'/('Inc' if f.suffix=='.h' else 'Src')/f.name
 if dest.exists() and dest.read_bytes()!=f.read_bytes():raise SystemExit('Conflict. Use a fresh project copy: '+str(dest))
 if not dest.exists():files[dest]=f.read_bytes()
if a.lesson!=24:
 main=root/'Core/Src/main.c'
 src=main.read_bytes()
 nl=b'\r\n' if b'\r\n' in src else b'\n'
 for tag,stmt in [(b'Includes',b'#include "lesson.h"'),(b'2',b'  Lesson_Run();')]:
  left=b'/* USER CODE BEGIN '+tag+b' */'
  right=b'/* USER CODE END '+tag+b' */'
  if src.count(left)!=1 or src.count(right)!=1:raise SystemExit('Unexpected user sections')
  start=src.index(left)+len(left);end=src.index(right)
  old=src[start:end].strip()
  if stmt.strip() in old.splitlines():continue
  if end<start or (tag==b'2' and old) or stmt.strip() in src:raise SystemExit('Review custom user code manually')
  src=src[:end].rstrip()+nl+stmt+nl+b'  '+src[end:]
 if src!=main.read_bytes():files[main]=src
else:print('Add lesson.h and call Lesson_Run from StartDefaultTask manually.')
for f in files:print(f)
if not a.apply:raise SystemExit('Preview only. Use --apply to install.')
if files:
 with zipfile.ZipFile(root.parent/(root.name+'-lesson-'+str(time.time_ns())+'.zip'),'x') as z:
  for f in files:
   if f.exists():z.write(f,f.relative_to(root))
  z.writestr('new-files.txt','\n'.join(str(f.relative_to(root)) for f in files if not f.exists()))
 for f,data in files.items():f.write_bytes(data)
print('Done. Check peripherals and refresh the project.')
