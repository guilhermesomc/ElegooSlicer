import subprocess, sys
from pathlib import Path
exe=Path(sys.argv[1]).resolve()
output=Path(sys.argv[2]).resolve()
result=subprocess.run([str(exe),'--help'],cwd=str(exe.parent),
                      stdout=subprocess.PIPE,stderr=subprocess.STDOUT,timeout=30)
output.write_bytes(result.stdout)
print(result.stdout.decode('utf-8',errors='replace')[:8000],flush=True)
print('Startup exit code:',result.returncode,'hex:',hex(result.returncode & 0xffffffff),flush=True)
if result.returncode: raise SystemExit('Slicer CLI startup failed')
