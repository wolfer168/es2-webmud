"""雪山（d/xueshan/）：雪嶺村、雪山山頂與神秘洞穴、解牲技巧、追風劍任務。

設計與使用者決定見 docs/AREA_XUESHAN.md。
"""
from pathlib import Path
import json
import re

ROOT = Path(__file__).resolve().parents[1]
MUD = ROOT / 'source' / 'upstream' / 'mudlib'
X = MUD / 'd' / 'xueshan'
OPP = {'north': 'south', 'south': 'north', 'east': 'west', 'west': 'east', 'northeast': 'southwest',
       'southwest': 'northeast', 'northwest': 'southeast', 'southeast': 'northwest', 'enter': 'out', 'out': 'enter',
       'eastup': 'westdown', 'westdown': 'eastup', 'westup': 'eastdown', 'eastdown': 'westup',
       'northup': 'southdown', 'southdown': 'northup'}
NOSTART = set('﹗！？﹖，﹐。﹒、；﹔：﹕」』）】〉》…')
OLD = {'hut', 'old_pine', 'mountainside', 'summit', 'secret_cave'}   # 舊站原文


def read(p):
    return p.read_text(encoding='utf-8')


def exits(stem):
    m = re.search(r'set\("exits", \(\[(.*?)\]\)\);', read(X / (stem + '.c')), re.S)
    return dict(re.findall(r'"([a-z]+)" : "(/[^"]+)"', m.group(1)))


def exits_of(p):
    m = re.search(r'set\("exits", \(\[(.*?)\]\)\);', read(p), re.S)
    return m.group(1)


def long_of(stem):
    return re.search(r'@LONG\n(.*?)\nLONG', read(X / (stem + '.c')), re.S).group(1)


def wrap(s, w=70, first=4):
    out, n = '', first
    for ch in s:
        cw = 2 if ord(ch) > 127 else 1
        if n + cw > w and ch not in NOSTART:
            out += '\n'
            n = 0
        out += ch
        n += cw
    return out.split('\n')


def test_rooms_and_exits():
    rooms = sorted(p.stem for p in X.glob('*.c'))
    assert len(rooms) == 24
    assert exits('path1')['north'] == '/d/graveyard/forest_w'
    assert '"south" : "/d/xueshan/path1"' in read(MUD / 'd/graveyard/forest_w.c')
    for r in rooms:
        for d, t in exits(r).items():
            # 山頂往下、洞穴往外是單向（上去要 search 道路、進洞要 push 石壁）。
            if t.startswith('/d/xueshan/') and d in OPP and (r, d) not in {('summit', 'eastdown'), ('secret_cave', 'out')}:
                back = exits(t.rsplit('/', 1)[1])
                assert back.get(OPP[d]) == '/d/xueshan/' + r, (r, d, t)
        s = read(X / (r + '.c'))
        assert re.search(r'set\("map/area", "(雪山|雪嶺村)"\);', s), r


def test_new_room_text_layout():
    for p in X.glob('*.c'):
        if p.stem in OLD:
            continue
        lines = wrap(long_of(p.stem))
        assert 3 <= len(lines) <= 4, p.stem
        assert len(lines[-1]) >= 6, p.stem
        assert '\n' not in long_of(p.stem), p.stem


def test_hidden_passages():
    assert 'add_action("do_search", "search");' in read(X / 'mountainside.c')
    assert '你的身影緩緩的消失在雪山的深處。' in read(X / 'mountainside.c')
    s = read(X / 'summit.c')
    assert 'add_action("do_push", "push");' in s and '(push)' in s
    assert '你要用手挖嗎？你是小狗嗎？還是去找把鋤頭來吧 ...' in read(X / 'old_pine.c')
    g = json.loads(read(ROOT / 'web/world_static_map.json'))
    ids = [n for n in g['nodes'] if n['id'].startswith('/d/xueshan/')]
    assert len(ids) == 24 and {n['area'] for n in ids} == {'雪山', '雪嶺村'}
    cmds = {(e['from'], e.get('cmd')) for e in g['edges'] if e.get('hidden')}
    assert ('/d/xueshan/mountainside', 'search 道路') in cmds and ('/d/xueshan/summit', 'push 石壁') in cmds
    # 五堂鎮菜田北邊的籬笆破洞（使用者指示，2027-01-01）：要 enter 破洞 才過得去，不是一般出口。
    assert ('/d/wutang/field1', 'enter 破洞') in cmds and ('/d/xueshan/wild_slope', 'enter 破洞') in cmds
    assert 'wild_slope' not in str(exits_of(MUD / 'd/wutang/field1.c')) and 'field1' not in str(exits('wild_slope'))
    assert exits('forest_edge')['south'] == '/d/xueshan/wild_slope'


def test_task_npcs_no_slave():
    for p in ['d/xueshan/npc/hsiao_li_ying.c', 'd/xueshan/npc/hunter.c', 'd/xueshan/npc/fur_trader.c',
              'd/swaylan/lunmay/npc/may_lan_wu.c', 'd/wutang/npc/yang_zlin.c', 'd/wutang/npc/smoke_fisher.c']:
        assert 'set("no_slave", 1);' in read(MUD / p), p


def test_butchery_rules():
    s = read(MUD / 'cmds/std/process.c')
    assert 'strength > lv / 20 + 1' in s
    assert 'random(me->query_attr("cps") / 10) + 1' in s and 'corpse->query("butcher/total")' in s
    assert 'random(10000) < lv * 5' in s
    assert '"/d/longan/npc/black_dragon"' in s
    assert '"/d/mengjia/npc/white_tiger"    : ({ 0, "/d/obj/whole_tiger_skin", "/d/obj/tiger_bone" })' in s
    assert '"/d/chin/npc/nightmare_tiger"   : ({ 0, "/d/obj/whole_tiger_skin", "/d/obj/tiger_bone" })' in s
    assert '"/d/luocheng/npc/yonghe"        : ({ 0, "/d/obj/yonghe_hide", "/d/obj/beast_beak" })' in s
    c = read(MUD / 'adm/daemons/chard.c')
    assert 'corpse->set ("beast_strength"' in c and 'random (100) < 5' in c and '/d/obj/prey_corpse' in c
    k = read(MUD / 'feature/char/skill.c')
    assert '"butchery":             "str"' in k and 'query_attr("cor", 1) < query_attr("str", 1)' in k
    # 120 級起，每 10 級擲（定力/2）%，先定會加、再挑膂力膽識較低的（使用者指示，2027-01-01）。
    assert 'if( lv < 120 ) continue;' in k and 'random(200) >= query_attr("cps")' in k
    assert k.index('random(200) >= query_attr("cps")') < k.index('attr = query_attr("cor", 1) < query_attr("str", 1)')
    assert '"butchery":"解牲技巧"' in read(MUD / 'data/chinese.o')
    assert (MUD / 'docs/help/butchery.txt').exists()
    for f, price in [('game_meat', 200), ('prime_meat', 800), ('wild_beast_meat', 2500),
                     ('rough_hide', 3000), ('thick_hide', 15000), ('wild_beast_hide', 40000)]:
        t = read(MUD / 'd/obj' / (f + '.c'))
        assert f'set("butcher_price", {price});' in t and f'set("base_value", {price * 5 // 8});' in t, f


def test_equipment_values():
    def has(p, *keys):
        t = read(MUD / p)
        for k in keys:
            assert k in t, (p, k)
    has('d/xueshan/obj/storm_chasers_sword.c', '"damage_vs_ice": 50', '"damage": 10', '"attack": 50')
    has('d/wutang/npc/obj/silk_fishing_stick.c', '"halieutics": 30', '"cps": 2', 'add_action("do_crash", "crash");')
    has('d/xueshan/npc/obj/cloudy_silk_cloth.c', '"awarness": 50', '"armor": 5', '"armor_vs_ice": 100')
    has('d/xueshan/npc/obj/whip_of_evil_beauties.c', '"spell": 10', '"magic": 10', '"wis": 1')
    has('d/xueshan/npc/obj/snow_white_gloves.c', '"move": 10', '"wittiness": 25', '"armor": 10')
    has('d/chin/npc/obj/lightning_bomb.c', '#define FIRE_DAMAGE 200', '#define WIND_DAMAGE 100', 'destruct(this_object());')
    assert '"/d/chin/npc/obj/lightning_bomb" : 1' in read(MUD / 'd/chin/npc/pan_chao.c')
    assert 'bamboo_fishing_rod' in read(MUD / 'd/wutang/npc/smoke_fisher.c')
    moved = read(MUD / 'adm/etc/moved_paths')
    for a, b in [('/custom/legacy_npc/hsiao_li_ying', '/d/xueshan/npc/hsiao_li_ying'),
                 ('/custom/weapon/sword/storm_chasers_sword', '/d/xueshan/obj/storm_chasers_sword')]:
        assert f'{a} {b}' in moved


def test_haoyun_pike_quest():
    # 浩雲槍訣（使用者定案，2027-01-02）：松林老太婆指點 → 白蛇洞 read 字 頓悟。
    g = read(X / 'npc/gammer.c')
    assert 'set("no_slave", 1);' in g and '"/d/lee/obj/watermelon"' in g
    for line in ('你去過李家村﹖', '那能不能幫老婆婆個忙﹖', '老太婆一輩子沒求過人﹐今天也不好白吃別人的西瓜﹐是不﹖'):
        assert line in g
    assert 'npc/gammer' in read(X / 'pine_wood.c')
    c = read(X / 'secret_cave.c')
    assert 'add_action("do_read", "read");' in c and '(read)' in c
    assert '#define NEED_LIT  21' in c and '#define NEED_PIKE 31' in c and '"xueshan/haoyun_hint"' in c
    k = read(MUD / 'daemon/skill/haoyun_pike.c')
    assert 'usage == "twohanded pike"' in k and '"apply/intimidate"' in k and 'start_busy' not in k
    assert '"haoyun pike":"浩雲槍訣"' in read(MUD / 'data/chinese.o')
    assert (MUD / 'docs/help/haoyun_pike.txt').exists()
    assert (ROOT / 'docs/martial_arts/共通_浩雲槍訣.md').exists()
