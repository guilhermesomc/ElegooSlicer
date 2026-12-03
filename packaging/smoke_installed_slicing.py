import json, os, sys, struct, math, subprocess, re
from pathlib import Path
root=Path(__file__).resolve().parents[1]
work=root/'smoke'; work.mkdir(exist_ok=True)
profiles=root/'resources/profiles/Elegoo'
by_name={}
for path in sorted(profiles.rglob('*.json')):
    data=json.loads(path.read_text(encoding='utf-8-sig'))
    if isinstance(data,dict) and 'name' in data: by_name[data['name']]=data
def flatten(name, seen=()):
    if name in seen: raise RuntimeError('Profile inheritance cycle')
    data=by_name[name]
    merged=flatten(data['inherits'],seen+(name,)) if data.get('inherits') else {}
    merged.update(data); merged.pop('inherits',None)
    return merged
names={'machine':'Elegoo Centauri Carbon 2 0.4 nozzle',
       'process':'0.20mm Standard @Elegoo CC2 0.4 nozzle','filament':'Elegoo PLA @ECC2'}
for kind,name in names.items():
    data=flatten(name)
    (work/(kind+'.json')).write_text(json.dumps(data,ensure_ascii=False),encoding='utf-8')
    print('Resolved',kind,name,len(data),'settings',flush=True)
verts=[(118,118,0),(138,118,0),(138,138,0),(118,138,0),(118,118,20),(138,118,20),(138,138,20),(118,138,20)]
faces=[(0,2,1),(0,3,2),(4,5,6),(4,6,7),(0,1,5),(0,5,4),(1,2,6),(1,6,5),(2,3,7),(2,7,6),(3,0,4),(3,4,7)]
with (work/'cube.stl').open('wb') as file:
    file.write(b'Offline slicing fixture'.ljust(80,b'\0')+struct.pack('<I',len(faces)))
    for face in faces:
        a,b,c=[verts[i] for i in face]
        u=[b[i]-a[i] for i in range(3)]; v=[c[i]-a[i] for i in range(3)]
        n=(u[1]*v[2]-u[2]*v[1],u[2]*v[0]-u[0]*v[2],u[0]*v[1]-u[1]*v[0])
        length=math.sqrt(sum(x*x for x in n))
        file.write(struct.pack('<12fH',*[x/length for x in n],*a,*b,*c,0))
out=work/'output'; out.mkdir(exist_ok=True)
exe=Path(sys.argv[1]).resolve()
args=[str(exe),'--slice','0','--load-settings',str(work/'machine.json')+';'+str(work/'process.json'),
      '--load-filaments',str(work/'filament.json'),'--outputdir',str(out),str(work/'cube.stl')]
print('Running offline CC2 cube slicing',flush=True)
result=subprocess.run(args,cwd=str(exe.parent),stdout=subprocess.PIPE,stderr=subprocess.STDOUT,timeout=300)
(work/'slice.log').write_bytes(result.stdout)
print(result.stdout.decode('utf-8',errors='replace')[-14000:],flush=True)
if result.returncode: raise SystemExit('Slicer exited with code '+str(result.returncode))
gc=list(out.rglob('*.gcode'))
if not gc: raise SystemExit('No G-code generated')
for path in gc:
    text=path.read_text(encoding='utf-8',errors='replace')
    count=len(re.findall(r'^G[123]\s+[^\r\n]*\bE-?(?:\d|\.\d)',text,re.M))
    print('Generated',path.name,path.stat().st_size,'bytes;',count,'extrusion moves',flush=True)
    if path.stat().st_size < 10000 or count < 100: raise SystemExit('Incomplete cube G-code')
print('Offline CC2 slicing passed.',flush=True)
