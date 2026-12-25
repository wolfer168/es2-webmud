"""地圖人物的 ID 要列齊單詞與相鄰組合，且不加完整 ID 以外的字（CLAUDE.md「ID 要列齊、不加外來字」）。"""
from pathlib import Path
import re

MUD = Path(__file__).resolve().parents[1] / 'source' / 'upstream' / 'mudlib'
# 程式自己認人用的內部記號，不是給玩家打的。
MARKERS = {'__ID_ARBAO__', '__ID_GAMMER__', 'snow_inn_waiter'}


def expected(full):
    words = full.split(' ')
    ids = {' '.join(words[a:b]) for a in range(len(words)) for b in range(a + 1, len(words) + 1)}
    for w in words:
        ids.update(w.split('-'))
    return ids


def npc_ids():
    for f in sorted((MUD / 'd').rglob('npc/**/*.c')):
        if 'obj' in f.relative_to(MUD).parts:
            continue
        text = re.sub(r'^[ \t]*//.*$', '', f.read_text(encoding='utf-8'), flags=re.M)
        for m in re.finditer(r'set_name\s*\([^;]*?\(\{([^;]*?)\}\)\s*\)', text):
            ids = re.findall(r'"([^"]*)"', m[1])
            if ids and not re.search(r'\w\[', m[1]):
                yield f.relative_to(MUD), ids


def test_expected():
    assert expected('alen sam wang') == {'alen sam wang', 'alen sam', 'sam wang', 'alen', 'sam', 'wang'}
    assert expected('au-chin') == {'au-chin', 'au', 'chin'}


def test_npc_ids_complete():
    rows = list(npc_ids())
    assert len(rows) > 300
    bad = []
    for f, ids in rows:
        want, have = expected(ids[0]), set(ids) - MARKERS
        if want != have:
            bad.append(f'{f}: 缺 {sorted(want - have)}，多 {sorted(have - want)}')
    assert not bad, '\n'.join(bad)


if __name__ == '__main__':
    test_expected()
    test_npc_ids_complete()
    print('ok')
