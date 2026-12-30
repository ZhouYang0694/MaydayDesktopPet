#!/usr/bin/env python3
"""Write standard Win32 resources using just Python's standard library."""
from pathlib import Path
from struct import pack, unpack_from
import sys

root = Path(__file__).resolve().parents[1]


def align(data):
    return data + b'\0' * (-len(data) % 4)


def resource(type_id, item_id, data, lang=0x804, flags=0x1030):
    header = pack('<IIHHHHIHHII', len(data), 32, 0xffff, type_id,
                  0xffff, item_id, 0, flags, lang, 0, 0)
    return header + align(data)


def wide(text):
    return (text+'\0').encode('utf-16le')


def version_record(key, value=b'', children=(), text=True):
    body = align(b'\0'*6 + wide(key)) + value
    for child in children:
        body = align(body) + child
    return pack('<HHH', len(body), len(value)//(2 if text else 1), int(text)) + body[6:]


def version():
    fields = dict(FileDescription='五月之约', ProductName='五月之约',
                  FileVersion='2.0.0.0', ProductVersion='2.0',
                  OriginalFilename='Mayday.exe', InternalName='Mayday')
    table = version_record('080404B0', children=[
        version_record(k, wide(v)) for k, v in fields.items()
    ])
    strings = version_record('StringFileInfo', children=[table])
    translation = version_record('Translation', pack('<HH', 0x804, 1200), text=False)
    languages = version_record('VarFileInfo', children=[translation])
    info = pack('<13I', 0xFEEF04BD, 0x10000, 0x20000, 0, 0x20000, 0,
                63, 0, 0x40004, 1, 0, 0, 0)
    return version_record('VS_VERSION_INFO', info, [strings, languages], False)


def build():
    result = resource(0, 0, b'', 0, 0)
    icon = (root/'artwork/icon/Mayday.ico').read_bytes()
    reserved, kind, n = unpack_from('<HHH', icon)
    assert reserved == 0 and kind == 1 and n == 7
    group = icon[:6]
    for i in range(n):
        start = 6 + 16*i
        size, offset = unpack_from('<II', icon, start+8)
        payload = icon[offset:offset+size]
        assert len(payload) == size and payload[:4] == b'\x89PNG'
        result += resource(3, i+1, payload)
        group += icon[start:start+12] + pack('<H', i+1)
    result += resource(14, 101, group)
    result += resource(16, 1, version())
    result += resource(24, 1, (root/'windows/Mayday.manifest').read_bytes(), 0)
    return result


if __name__ == '__main__':
    Path(sys.argv[1]).write_bytes(build())
