import importlib.util
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def _load():
    spec = importlib.util.spec_from_file_location('bpc', ROOT / 'tools/build_player_codex.py')
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod


def test_level_calc_data_from_class_and_race_daemons():
    d = _load().level_calc_data()
    classes = {c['id']: c for c in d['classes']}
    assert list(classes) == ['fighter', 'taoist', 'alchemist', 'soldier', 'scholar', 'monk', 'thief', 'commoner']
    assert classes['fighter']['name'] == '武者'
    assert [i['name'] for i in classes['fighter']['items']] == ['實戰經驗', '武術造詣', '武學之道']
    assert [i['name'] for i in classes['commoner']['items']] == ['江湖歷練']
    races = {r['id']: r for r in d['races']}
    assert len(races) == 12 and d['races'][0]['id'] == 'human'
    assert races['yaksa']['base'] == 140 and races['yaksa']['caps']['scholar'] == -1
    assert races['human']['caps']['fighter'] == 50 and races['human']['caps']['commoner'] == 50
    # 縮寫照 docs/名詞對照.md（厭火是 yd）
    assert races['yenhold']['abbr'] == 'yd' and races['avatar']['abbr'] == ''
    assert classes['monk']['abbr'] == 'bn'


def test_template_has_level_calc():
    s = (ROOT / 'tools/codex_player_template.html').read_text(encoding='utf-8')
    assert "{ key: 'level', label: '升級經驗' }" in s
    assert 'if (cur === \'level\') return renderLevel();' in s
    # 職業只列能擔任的，目前／目標等級是下拉選單，結果分「下一級」「目標等級」兩段並列尚需
    assert 'R.caps[c.id] > 1' in s
    assert 'id="level-cur"' in s and '<select id="level-lv"' in s
    assert '升到下一級' in s and '升到目標等級' in s and '起尚需' in s


def test_jeweller_draw_list_in_player_codex():
    # 珍寶商人收河魚腹珠抽獎的獎品清單要列在圖鑑（不列機率；使用者指示，2026-11-21）。
    mod = _load()
    code = (ROOT / 'source/upstream/mudlib/d/wutang/npc/jeweller.c').read_text(encoding='utf-8')
    items = {'/custom/item/super_skin': {}, '/obj/money/gold': {}}
    got = mod.prize_list(code, items)
    assert ('/custom/item/super_skin', 1) in got and ('/obj/money/gold', 10) in got
    s = (ROOT / 'tools/codex_player_template.html').read_text(encoding='utf-8')
    assert '拿河魚腹珠給他，一顆抽一次，可能得到：' in s and '兌換（河魚腹珠抽獎）：' in s
