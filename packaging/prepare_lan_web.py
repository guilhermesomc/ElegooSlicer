"""Check and unpack the release's LAN printer web UI, with cloud RTC disabled."""
from pathlib import Path
import hashlib
import io
import re
import urllib.request
import zipfile

URL = 'https://github.com/elegooofficial/elegoo-fdm-web/releases/download/20260625/lan_service_web.zip'
SHA256 = '4a30bb542e135dfb9d8b6df7f1f0cfc6afe29b2ac7d05c1e0f02ad4611e86266'
root = Path(__file__).resolve().parents[1]
payload = urllib.request.urlopen(URL, timeout=120).read()
if hashlib.sha256(payload).hexdigest() != SHA256:
    raise SystemExit('LAN web archive hash mismatch')
destination = root / 'resources/plugins/elegoolink/web/lan_service_web'
destination.mkdir(parents=True, exist_ok=True)
with zipfile.ZipFile(io.BytesIO(payload)) as archive:
    for member in archive.infolist():
        path = (destination / member.filename).resolve()
        if not path.is_relative_to(destination.resolve()): raise SystemExit('Unsafe archive entry')
        if member.is_dir(): path.mkdir(parents=True, exist_ok=True)
        else:
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_bytes(archive.read(member))
for path in destination.rglob('*.html'):
    text = path.read_text(encoding='utf-8')
    # Keep bundled LAN controls and camera WebSocket transport; no cloud RTC UI.
    text = re.sub(r'\buseRTC\s*:\s*!0\b', 'useRTC:!1', text)
    path.write_text(text, encoding='utf-8', newline='\n')
print('Verified and staged the LAN-only web resource archive.')
