#!/usr/bin/env python3
"""Inspect the x64 PE without running Windows code."""
from pathlib import Path
from struct import unpack_from
import sys
root = Path(__file__).resolve().parents[1]
program = Path(sys.argv[1]).read_bytes()
def u16(pos):
    return unpack_from('<H',program,pos)[0]


def u32(pos):
    return unpack_from('<I',program,pos)[0]


pe = u32(0x3c)
assert program[:2] == b'MZ' and program[pe:pe+4] == b'PE\0\0'
assert u16(pe+4) == 0x8664
opt = pe + 24
assert u16(opt) == 0x20b and u16(opt+68) == 2
assert u32(opt+16) and u32(opt+108) >= 3
section_base = opt + u16(pe+20)
sections = [unpack_from('<IIII',program,section_base + i*40+8)
            for i in range(u16(pe+6))]


def offset(rva):
    for virtual_size, address, raw_size, start in sections:
        if address <= rva < address + raw_size:
            return start+rva-address
    raise ValueError(f'Unexpected RVA {rva:x}')


imports = offset(u32(opt+120))
dlls = set()
while u32(imports+12):
    start = offset(u32(imports+12))
    dlls.add(program[start:program.index(0,start)].decode('ascii').lower())
    imports += 20
allowed = {'user32.dll','kernel32.dll','gdi32.dll','ole32.dll','msvcrt.dll',
           'advapi32.dll','shell32.dll','shcore.dll','comctl32.dll',
           'gdiplus.dll','ntdll.dll','oleaut32.dll','bcrypt.dll','ucrtbase.dll'}
assert not {d for d in dlls-allowed if not d.startswith('api-ms-win-')}, dlls
assert {'user32.dll','gdiplus.dll','shell32.dll'} <= dlls
resources = offset(u32(opt+128))
tree = {}


def walk(pos, key=()):
    assert len(key)<4
    for i in range(u16(pos+12)+u16(pos+14)):
        name, ptr = unpack_from('<II',program,pos+16+8*i)
        entry = resources+(ptr & 0x7fffffff)
        if ptr & 0x80000000:
            walk(entry,key+(name,))
        else:
            location = offset(u32(entry))
            tree[key+(name,)]=program[location:location+u32(entry+4)]


walk(resources)
assert tree[24,1,0] == (root/'windows/Mayday.manifest').read_bytes()
assert '五月之约'.encode('utf-16le') in tree[16,1,0x804]
assert '2.0.0.0'.encode('utf-16le') in tree[16,1,0x804]
group = tree[14,101,0x804]
assert unpack_from('<HHH',group) == (0,1,7)
sizes = []
for n in range(7):
    size, key = unpack_from('<IH',group,6+14*n+8)
    data = tree[3,key,0x804]
    assert len(data) == size and data[:4] == b'\x89PNG'
    sizes.append(unpack_from('>I',data,16)[0])
assert sizes == [16,24,32,48,64,128,256]
print(f'Windows x64 PE, GUI subsystem, Windows system DLLs, manifest and icons verified')
