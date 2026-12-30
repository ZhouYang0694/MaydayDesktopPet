#!/usr/bin/env python3
"""Allow only the public, compiled media in either installer."""
from pathlib import Path
import json
import struct
import sys

ROOT = Path(__file__).resolve().parents[1]


def verify(folder):
    groups = json.loads((ROOT/'references/collection.json').read_text(encoding='utf-8'))
    cards = {row['key'] for group in groups for row in group['versions']}
    stock = {'pink', 'future', 'golden', 'bunny', 'carrot', 'karaoke', 'heroes', 'signs'}
    art = {'E07', 'H04', 'F02', 'F03', 'F04', 'F05', 'F06', 'F08', 'F09', 'F10', 'F11', 'F12', 'F13',
           'G01', 'G02', 'G03'}
    assert {p.stem for p in (ROOT/'artwork/characters').glob('*.png')} == art
    assert {p.stem for p in (ROOT/'artwork/originals').glob('*.png')} == cards-stock-{'blue'}
    textures = {k+'.pet' for k in ((cards-stock) | art)}
    pages = {'cards/'+k+'.jpg' for k in cards}
    thumbs = {'thumbs/'+g['id']+'.png' for g in groups}
    actual = set()
    for path in folder.rglob('*'):
        assert not path.is_symlink(), path
        if path.is_dir():
            assert path.relative_to(folder).as_posix() in ('thumbs', 'cards')
            continue
        name = path.relative_to(folder).as_posix()
        actual.add(name)
        with path.open('rb') as f:
            header = f.read(32)
        if name in textures:
            assert header[:4] == b'MYD1' and path.stat().st_size > 1024, name
        if name in pages:
            assert header[:3] == b'\xff\xd8\xff', name
        if name in thumbs:
            assert header[:4] == b'\x89PNG' and struct.unpack_from('>II', header, 16) == (150, 112), name
    expected = textures | thumbs | pages
    assert actual == expected, sorted(actual ^ expected)
    print(f'Public media verified: {len(textures)} rigs, {len(pages)} cards, {len(thumbs)} thumbnails')


if __name__ == '__main__':
    verify(Path(sys.argv[1]))
