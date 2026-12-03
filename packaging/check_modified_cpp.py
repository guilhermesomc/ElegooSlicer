from pathlib import Path
import json, subprocess
root=Path.cwd()
wanted={
 'src/dev-utils/CrashReporter.cpp',
 'src/libslic3r/AppConfig.cpp',
 'src/slic3r/GUI/GUI_App.cpp',
 'src/slic3r/GUI/MainFrame.cpp',
 'src/slic3r/GUI/Preferences.cpp',
 'src/slic3r/GUI/Elegoo/HomeView.cpp',
 'src/slic3r/GUI/Elegoo/TelemetryEvents.cpp',
 'src/slic3r/GUI/Elegoo/UserLoginView.cpp',
 'src/slic3r/GUI/Widgets/WebView.cpp',
 'src/slic3r/Utils/Http.cpp',
 'src/slic3r/Utils/NetworkAgentFactory.cpp',
 'src/slic3r/Utils/Elegoo/ElegooLink.cpp',
 'src/slic3r/Utils/Elegoo/ElegooNetworkHelper.cpp',
 'src/slic3r/Utils/Elegoo/TelemetryReporter.cpp',
 'src/slic3r/Utils/Elegoo/UserNetworkManager.cpp',
}
entries=json.loads((root/'build-syntax/compile_commands.json').read_text(encoding='utf-8'))
checked=set()
for entry in entries:
    path=Path(entry['file']).resolve().relative_to(root.resolve()).as_posix()
    if path not in wanted or path in checked: continue
    command=entry['command']+' /Zs'
    # Keep the original implicit header context, reading it normally instead
    # of building the very large precompiled-header binaries for this check.
    if 'libslic3r_gui.dir' in command:
        command+=' /FI"'+str(root/'src/slic3r/pchheader.hpp')+'"'
    elif 'libslic3r.dir' in command:
        command+=' /FI"'+str(root/'src/libslic3r/pchheader.hpp')+'"'
    print('Checking',path,flush=True)
    result=subprocess.run(command,cwd=entry['directory'],capture_output=True,text=True,errors='replace')
    output=result.stdout+'\n'+result.stderr
    if result.returncode:
        (root/'build-syntax/last-syntax-error.log').write_text(output,encoding='utf-8')
        print(output[-24000:],flush=True)
        raise SystemExit(result.returncode)
    print('PASS',path,flush=True)
    checked.add(path)
missing=wanted-checked
if missing: raise SystemExit('Missing compiler entries: '+', '.join(sorted(missing)))
print('All',len(checked),'changed C++ translation units passed syntax and type checking.')

