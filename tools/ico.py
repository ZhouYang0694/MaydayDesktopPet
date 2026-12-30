#!/usr/bin/env python3
from pathlib import Path
import struct
import sys

root=Path(sys.argv[1])
sizes=(16,24,32,48,64,128,256)
header=struct.pack('<HHH',0,1,len(sizes))
data=b''
for n in sizes:
    icon=(root/f'{n}.png').read_bytes()
    assert icon.startswith(b'\x89PNG') and struct.unpack('>II',icon[16:24])==(n,n)
    header+=struct.pack('<BBBBHHII',n%256,n%256,0,0,1,32,len(icon),6+16*len(sizes)+len(data))
    data+=icon
(root/'Mayday.ico').write_bytes(header+data)
