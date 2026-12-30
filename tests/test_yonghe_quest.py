"""雍和任務（羅城 → 龍安 → 六甲山 → 水月村）的檔案檢查。設計見 docs/AREA_LUOCHENG.md 第五節。"""
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
MUD = ROOT / 'source' / 'upstream' / 'mudlib'


def read(p):
    return Path(p).read_text(encoding='utf-8')


def test_town_talk_chain():
    h = read(MUD / 'd/luocheng/npc/yonghe_quest.h')
    assert 'luocheng_yonghe/stage' in h
    for f, word in (('d/npc/ghost/ghost_child.c', '霜兒'), ('d/luocheng/npc/old_huang.c', '雍和'),
                    ('d/luocheng/npc/innkeeper.c', '書生'), ('d/longan/npc/scholar_wang.c', '願意')):
        s = read(MUD / f)
        assert 'yonghe_quest.h' in s and 'relay_say' in s and word in s, f
    for f in ('d/luocheng/npc/old_huang.c', 'd/luocheng/npc/innkeeper.c', 'd/shuiyue/npc/yu_tian_shan.c'):
        assert 'set("no_slave", 1);' in read(MUD / f), f


def test_book_pill_wall():
    room = read(MUD / 'd/luocheng/secret_room.c')
    assert 'add_action("do_search", "search")' in room and '/d/luocheng/obj/shanhai_book' in room and '(search)' in room
    assert '"shanhai book", "book"' in read(MUD / 'd/luocheng/obj/shanhai_book.c')
    assert 'yh_stage(me) < 6' in read(MUD / 'd/longan/npc/scholar_wang.c')
    assert 'yonghe_fire' in read(MUD / 'd/longan/npc/obj/fire_pill.c')
    cave = read(MUD / 'd/luocheng/peak_cave.c')
    assert 'add_action("do_break", "break")' in cave and 'yonghe_fire' in cave and '(break)' in cave


def test_beast_and_rewards():
    b = read(MUD / 'd/luocheng/npc/yonghe.c')
    assert '"brutal beast", "beast"' in b and 'set_beast(10);' in b
    assert b.index('set_attr("con", 70)') < b.index('setup();')
    for s in ('一道黑影閃過﹐雍和已經不見了！', 'ice_spell', 'spit_poison', 'escape_once', 'yonghe_head',
              'brutal_beasts_claw', 'brutal_beasts_tail', '"/d/luocheng/square"'):
        assert s in b, s
    helm = read(MUD / 'd/shuiyue/npc/obj/skull_helmet.c')
    assert '"armor_vs_fire": 100' in helm and '"armor_vs_ice": 100' in helm and '"armor": 45' in helm and '"int": 2' in helm
    yu = read(MUD / 'd/shuiyue/npc/yu_tian_shan.c')
    assert '/d/npc/obj/dragon_pearl' in yu and '/d/shuiyue/npc/obj/skull_helmet' in yu
    moved = read(MUD / 'adm/etc/moved_paths')
    for old in ('/custom/armor/hand/brutal_beasts_claw', '/custom/armor/waist/brutal_beasts_tail',
                '/custom/armor/head/skull_helmet', '/d/longan/npc/obj/dragon_pearl'):
        assert old in moved, old
