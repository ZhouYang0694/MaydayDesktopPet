#!/usr/bin/env python3
"""Package only compiled Windows files for a separate installation check."""
from pathlib import Path
import hashlib
import subprocess
import sys
import zipfile

root = Path(__file__).resolve().parents[1]
build = root / 'build'
subprocess.run([sys.executable, 'tests/Collection.py', 'build/media'], cwd=root, check=True)
subprocess.run([sys.executable, 'tests/Windows.py', 'build/Mayday.exe'], cwd=root, check=True)
inputs = [build/'Mayday.exe', build/'WindowsCheck.exe']
inputs += [p for p in sorted((build/'media').rglob('*')) if p.is_file()]
target = root/'build/windows-input.zip'
with zipfile.ZipFile(target, 'w', compression=zipfile.ZIP_DEFLATED, compresslevel=1) as archive:
    for path in inputs:
        archive.write(path, path.relative_to(build))
print(target.name, hashlib.sha256(target.read_bytes()).hexdigest())
