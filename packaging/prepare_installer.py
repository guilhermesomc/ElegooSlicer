from pathlib import Path
import shutil

root = Path(__file__).resolve().parents[1]
stage = root/'build-lan/stage'
if not (stage/'local-slicer-lan.exe').is_file(): raise SystemExit('Compiled LAN executable missing')
for name in ['Set-LanNetworkRules.ps1','public-address-ranges.json']:
    shutil.copyfile(root/'packaging'/name, stage/name)
for name in ['LICENSE.txt','README_LAN.md']:
    shutil.copyfile(root/name, stage/name)
files = sorted(p for p in stage.rglob('*') if p.is_file())
directories = sorted((p for p in stage.rglob('*') if p.is_dir()), key=lambda p: len(p.parts), reverse=True)
def quote(path):
    relative = path.relative_to(stage).as_posix().replace('/', '\\')
    if any(c in relative for c in ['"','\n','\r']) or '..' in Path(relative).parts:
        raise ValueError('Unsafe installer entry')
    return relative.replace('$', '$$')
lines = ['Delete "$INSTDIR\\'+quote(p)+'"' for p in files]
lines += ['RMDir "$INSTDIR\\'+quote(p)+'"' for p in directories]
(root/'packaging/stage-uninstall.nsh').write_text('\n'.join(lines)+'\n', encoding='utf-8')
print('Prepared installer manifest for',len(files),'files.')
