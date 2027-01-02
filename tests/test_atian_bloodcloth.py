# 清風刀任務起點：青邪宮枯井底的傻姑阿畋交出血衣（使用者定案，2027-01-02；docs/AREA_CHIN.md）。
from pathlib import Path

MUD = Path(__file__).resolve().parents[1] / 'source' / 'upstream' / 'mudlib'


def read(p):
    return (MUD / p).read_text(encoding='utf-8')


def test_girl_dialogue_flow():
    s = read('d/chin/npc/fool_girl.c')
    assert '"知恩圖報"' in s and 'word == "能"' in s
    # 只認男性武者（舊站）
    assert 'me->query("gender") == "male" && me->query_class() == "fighter"' in s
    assert 'query("atian_broom")' in s
    assert '#define BLOODCLOTH  "/d/chin/npc/obj/bloodcloth"' in s
    assert 'set("no_slave", 1);' in s
    # 舊站原句照用（只統一標點）
    for line in ('我才不要你這個醜不拉雞的東西咧！', '直恩原來是去偷天朝軍營的大鐵炮啊！媽媽常叫我要行蝦漲咿 ...',
                 '你能幫傻姑送去嗎？', '直恩等等我！傻姑要來幫你偷炮了！'):
        assert line in s
    # 交出血衣後爬出井（消失），區域重置才回來
    assert 'destruct(this_object());' in s


def test_items():
    b = read('d/chin/npc/obj/bloodcloth.c')
    assert 'set_name("血衣", ({ "bloodcloth" }));' in b
    m = read('d/snow/npc/obj/broom.c')
    assert 'set_name("掃把", ({ "broom" }));' in m and 'set("atian_broom", 1);' in m
    assert '"/d/snow/npc/obj/broom"' in read('d/snow/npc/yu.c')


def test_jump_well_faint():
    s = read('d/chin/h12.c')
    assert 'me->query_level() <= 1 || me->query_skill("dodge", 1) < 30' in s
    assert 'me->unconcious();' in s
    g = (MUD.parents[2] / 'tools' / 'build_chin_area.py').read_text(encoding='utf-8')
    assert 'me->query_level() <= 1 || me->query_skill("dodge", 1) < 30' in g
