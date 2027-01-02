"""玩家圖鑑：每個有說明檔的門派都要有門派分類，說明檔列的技能都要收錄（漏了會讓玩家在圖鑑上找不到）。"""
import importlib.util
import json
import re
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parents[1]


@pytest.fixture(scope='module')
def codex(tmp_path_factory):
    spec = importlib.util.spec_from_file_location('bpc', ROOT / 'tools/build_player_codex.py')
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    out = tmp_path_factory.mktemp('codex') / 'codex.html'
    mod.main(out)
    html = out.read_text(encoding='utf-8')
    data, _ = json.JSONDecoder().raw_decode(html[html.index('"areas":[') - 1:])
    return mod, data


def test_every_faction_help_has_faction_card(codex):
    mod, data = codex
    want = set()
    for f in mod.HELP_DIR.glob('*.*.txt'):
        first = f.read_text(encoding='utf-8').split('\n', 1)[0]
        m = re.match(r'○\s*(.+)資料\s*$', first)
        if m and not f.stem.startswith('race.'):
            want.add(m.group(1))
    assert want - {f['name'] for f in data['factions']} == set()


def test_faction_help_skills_are_listed(codex):
    mod, data = codex
    skills = {s['id']: s for s in data['skills']}
    names = {s['name'] for s in data['skills']}
    basics = {s['name'] for s in data['skills'] if s['basic']}
    help_skills = mod.help_faction_skills(mod.load_help(), mod.puzzle_skills())
    zh = {c: mod.bc.zh(c) for codes in help_skills.values() for c in codes if mod.bc.zh(c) != c}
    assert set(zh.values()) - names == set()
    for f in data['factions']:
        have = {skills[i]['name'] for i in f['skills']}
        want = {zh[c] for c in help_skills.get(f['name'], []) if c in zh} - basics
        assert want - have == set(), f['name']


def test_shared_and_basic_skills(codex):
    _, data = codex
    by_name = {s['name']: s for s in data['skills']}
    assert by_name['潛行伏進之技']['basic']
    owners = lambda n: {f['name'] for f in data['factions'] if by_name[n]['id'] in f['skills']}
    assert owners('茅山法術') == {'幻霧觀', '隱風觀', '靈雲觀'}
    assert owners('移形換影') == {'隱教'}
    assert owners('大悲咒') == {'寶蓮寺', '天月庵'}
    assert owners('善想禪要') == {'白象寺', '寶蓮寺', '天月庵'}


def test_unavailable_skills_are_in_other(codex):
    mod, data = codex
    soon = {s['name']: s for s in data['skills'] if s['soon']}
    assert {'丹道【仙異之術】', '丹道【長生之術】', '六陰絕識劍', '天邪神掌', '傲劍訣'} <= set(soon)
    in_faction = {i for f in data['factions'] for i in f['skills']}
    assert [n for n, s in soon.items() if s['id'] in in_faction or s['basic']] == []


def test_every_documented_skill_is_classified(codex):
    """有說明檔的技能：要嘛列在圖鑑，要嘛是解謎武功或寫進 UNLISTED_SKILLS（規則見 docs/PLAYER_CODEX_PLAN.md 第十二節）。"""
    mod, data = codex
    names = {s['name'] for s in data['skills']}
    skip = mod.puzzle_skills() | mod.UNLISTED_SKILLS
    known = {s['code']: s['name'] for s in mod.bc.collect()['skills']}
    missing = [c for c in mod.load_help() if c not in skip and known.get(c, mod.bc.zh(c)) not in names]
    assert missing == []


def test_offhand_basic_skill_follows_main_hand(codex):
    _, data = codex
    order = [s['name'] for s in data['skills'] if s['basic']]
    for main, off in (('劍術', '左手劍術'), ('刀法', '左手刀法'), ('斧術', '左手斧術'), ('錐法', '左手錐法'),
                      ('單手槍法', '左手槍法'), ('杖法', '左手杖法'), ('鎚法', '左手鎚法'), ('針術', '左手針術')):
        assert order.index(off) == order.index(main) + 1


def test_unique_category_for_weapons_and_armors(codex):
    """武器、防具各有「唯一」分類，原本的分類照樣列（使用者指示，2027-01-02）。"""
    _, data = codex
    for kind, slot in (('weapons', 'kind'), ('armors', 'slot')):
        uniq = [i for i in data[kind] if '唯一' in i['flags']]
        assert uniq
        assert all(i[slot] for i in uniq)
    page = (ROOT / 'tools/codex_player_template.html').read_text(encoding='utf-8')
    assert page.count("groups.push(['unique', '唯一'") == 2


def test_every_sold_weapon_is_listed(codex):
    """走得到的商人賣的武器都要列在圖鑑，會出詞綴的也不例外（使用者指示，2027-01-02）。"""
    mod, data = codex
    bc = mod.bc
    col = bc.collect()
    weapons = {w['id']: w for w in col['weapons']}
    placed = {p for r in mod.reachable(col['rooms']) - bc.MAP_HIDE for p in col['rooms'][r]['objects']}
    sold = set()
    for nid in placed & set(col['npcs']):
        code = bc.strip_comments(bc.read(ROOT / col['npcs'][nid]['file']))
        sold |= set(bc.path_mapping(bc.set_value(code, 'merchandise'), nid)) & set(weapons)
    listed = {(w['name'], w['ids'][0]) for w in data['weapons'] if any(k == 'shop' for k, _ in w['src'])}
    assert sold
    assert not {(weapons[p]['name'], weapons[p]['ids'][0]) for p in sold} - listed
    assert data['counts']['weapons'] == len(data['weapons'])
    page = (ROOT / 'tools/codex_player_template.html').read_text(encoding='utf-8')
    assert '!w.affix' not in page
