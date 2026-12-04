import re
from pathlib import Path

# 名詞對照（docs/名詞對照.md）要和遊戲字典、score 畫面一致，不要各寫各的。
ROOT = Path(__file__).resolve().parents[1]
MUD = ROOT / 'source' / 'upstream' / 'mudlib'
DOC = (ROOT / 'docs' / '名詞對照.md').read_text(encoding='utf-8')
DICT = dict(re.findall(r'"([^"]*)":"([^"]*)"', (MUD / 'data' / 'chinese.o').read_text(encoding='utf-8', errors='replace')))


def rows():
    for line in DOC.splitlines():
        cells = [c.strip() for c in line.strip().strip('|').split('|')]
        if line.startswith('|') and len(cells) >= 3 and cells[0] not in ('代碼', '要用') and not set(cells[0]) <= {'-'}:
            yield cells


def test_glossary_matches_dictionary():
    # 備註寫「依字典」的列，字典裡的詞必須一樣。
    checked = 0
    for code, name, note in (r for r in rows() if len(r) == 3):
        if '依字典' not in note:
            continue
        key = code if code in DICT else None
        if key is None:
            key = {'awarness': 'awarness'}.get(code, code)
        assert DICT.get(key) == name, (code, name, DICT.get(key))
        checked += 1
    assert checked >= 20


def test_attributes_match_score_screen():
    # score 畫面的屬性順序與名稱。
    src = (MUD / 'cmds' / 'usr' / 'score.c').read_text(encoding='utf-8')
    labels = re.findall(r'(膂力|膽識|悟性|靈性|定力|機敏|根骨|慧根) %s', src)
    codes = re.findall(r'query_attr \("(\w+)",1\)', src)
    seen = []
    for c in codes:
        if c not in seen:
            seen.append(c)
    table = {code: name for code, name, note in (r for r in rows() if len(r) == 3) if code in seen}
    assert [table[c] for c in seen[:8]] == labels


def test_abbreviations_match_who_options():
    # 職業、種族縮寫要和 who 指令的選項一致（和尚的內部代碼目前仍是 monk）。
    who = (MUD / 'cmds' / 'usr' / 'who.c').read_text(encoding='utf-8')
    code_of = dict(re.findall(r'"-(\w\w)":\s*"(\w+)"', who))
    n = 0
    for cells in rows():
        if len(cells) >= 4 and re.fullmatch(r'[a-z]{2}', cells[0]):
            assert code_of.get(cells[0]) == cells[2], cells
            n += 1
    assert n == 19
