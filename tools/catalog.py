#!/usr/bin/env python3
"""Build both native pickers and the source index from one catalogue."""
import json
import re
import sys
from pathlib import Path
from urllib.parse import urlsplit

ROOT = Path(__file__).resolve().parents[1]
MEMBERS = ['阿信', '怪兽', '石头', '玛莎', '冠佑']
CATALOG = ROOT / 'references' / 'collection.json'


def quote(text):
    return json.dumps(text, ensure_ascii=False)


def check(condition, detail):
    if not condition:
        raise ValueError(detail)


def compile_catalog(groups):
    check(groups[0]['id'] == 'orbs' and groups[0]['versions'][0]['key'] == 'pink', 'First launch')
    styles, cards = set(), set()
    rows = []
    links = ['# 名片出处', '', '点击每个场景下的来源名称即可查看原始页面。'
             '部分社交平台需要登录。原照保留在来源网站，不随桌宠分发。', '']
    for group in groups:
        key = group['id']
        check(re.fullmatch('[a-z]+', key) and key not in styles, key)
        styles.add(key)
        versions = []
        for card in group['versions']:
            name = card['key']
            check(re.fullmatch('[a-z]+', name) and name not in cards, name)
            cards.add(name)
            check(len(group['versions']) == 1 or card['variant'], name)
            fields = [quote(card[k]) for k in
                      ('key', 'variant', 'title', 'story', 'hint', 'credit', 'source')]
            check(card['story'] and card['hint'] and card['credit'], name)
            check(not re.search('首轮|首批|[A-Z][0-9]{2}', card['story']+card['hint']+card['title']), name)
            fields.extend([quote(card['members']), quote(' '.join(card['tags']))])
            cast = card.get('cast', [])
            if cast:
                check(card['members'] and 1 < len(set(cast)) == len(cast) <= 5, name)
            fields.append('{' + ','.join(str(MEMBERS.index(n)) for n in cast) + '}')
            versions.append('{' + ','.join(fields) + '}')
            links.extend(['## ' + card['title'], '', card['story'], ''])
            sources = [(card['credit'], card['source']), *card.get('more', {}).items()]
            for label, url in sources:
                parsed = urlsplit(url)
                check(parsed.scheme == 'https' and parsed.hostname and not parsed.username, name)
                check(not re.search('token|signature|xsec|authorization|\\s', url, re.I), name)
                links.append(f'- [{label}]({url})')
            links.append('')
        check(1 <= len(versions) <= 4, key)
        rows.append('{' + ','.join(quote(group[k]) for k in ('id', 'title', 'section')) +
                    ',{\n    ' + ',\n    '.join(versions) + '\n}}')
    return ',\n'.join(rows) + '\n', '\n'.join(links)


if __name__ == '__main__':
    text, sources = compile_catalog(json.loads(CATALOG.read_text(encoding='utf-8')))
    output = Path(sys.argv[1])
    output.parent.mkdir(exist_ok=True, parents=True)
    output.write_text(text, encoding='utf-8')
    readme = ROOT / 'references' / 'README.md'
    if '--index' in sys.argv:
        readme.write_text(sources, encoding='utf-8')
    else:
        check(readme.read_text(encoding='utf-8') == sources, 'Rebuild references with --index')
