"""地圖人物的 ID：不加完整 ID 以外的字，最後的名詞與連字號的空格寫法要列（CLAUDE.md「ID 要列齊、不加外來字」）。"""
from pathlib import Path
import re

MUD = Path(__file__).resolve().parents[1] / 'source' / 'upstream' / 'mudlib'
# 程式自己認人用的內部記號，不是給玩家打的。
MARKERS = {'__ID_ARBAO__', '__ID_GAMMER__', 'snow_inn_waiter'}


def npc_ids():
    for f in sorted((MUD / 'd').rglob('npc/**/*.c')):
        if 'obj' in f.relative_to(MUD).parts:
            continue
        text = re.sub(r'^[ \t]*//.*$', '', f.read_text(encoding='utf-8'), flags=re.M)
        for m in re.finditer(r'set_name\s*\([^;]*?\(\{([^;]*?)\}\)\s*\)', text):
            ids = re.findall(r'"([^"]*)"', m[1])
            if ids and not re.search(r'\w\[', m[1]):
                yield f.relative_to(MUD), ids


def problems(ids):
    full, have = ids[0], set(ids) - MARKERS
    plain = full.replace('-', ' ')
    out = [f'多 {x}' for x in sorted(have) if f' {x.replace("-", " ")} ' not in f' {plain} ']
    if len(ids) != len(set(ids)):
        out.append('重複')
    words = full.split(' ')
    # 「甲 of 乙」的名詞在 of 前面。
    noun = words[words.index('of') - 1] if 'of' in words else words[-1]
    if noun not in have and full != 'bandit thug':  # 毛賊照使用者的清單只列 bandit
        out.append(f'缺 {noun}')
    out += [f'缺 {w.replace("-", " ")}' for w in words if '-' in w and w in have and w.replace('-', ' ') not in have]
    return out


def test_rule_examples():
    assert problems(['wild boar', 'boar']) == []
    assert problems(['gong-sun wei', 'gong-sun', 'gong sun', 'wei']) == []
    assert problems(['novice', 'monk']) == ['多 monk']
    assert problems(['hsiao chu-san', 'hsiao', 'chu-san']) == ['缺 chu san']


def test_npc_ids():
    rows = list(npc_ids())
    assert len(rows) > 300
    bad = [f'{f}: {ids} {p}' for f, ids in rows if (p := problems(ids))]
    assert not bad, '\n'.join(bad)


if __name__ == '__main__':
    test_rule_examples()
    test_npc_ids()
    print('ok')
