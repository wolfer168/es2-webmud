from pathlib import Path

# 幫派信物與幫派專屬房間（docs/CLAN_HALL.md，使用者指示 2026-12-06）。
ROOT = Path(__file__).resolve().parents[1]
MUD = ROOT / 'source' / 'upstream' / 'mudlib'


def read(p):
    return (MUD / p).read_text(encoding='utf-8')


def test_design_doc_exists():
    assert (ROOT / 'docs' / 'CLAN_HALL.md').exists()


def test_clanset_is_arch_only():
    s = read('cmds/arch/clanset.c')
    assert 'SECURED_ARCH_COMMAND;' in s
    assert 'name == "none"' in s
    assert 'ensure_offline_symbol' in s and 'CLAN_D->set_pending(id, name);' in s
    # 存檔不能有空行
    assert '(: $1 != "" :)' in s


def test_daemon_only_trusts_clanset():
    s = read('daemon/misc/clan_d.c')
    assert '#define CLANSET_CMD  "/cmds/arch/clanset"' in s
    for fn in ('int register_clan', 'int set_pending', 'int grant'):
        body = s[s.index(fn):]
        body = body[:body.index('\n}\n')]
        assert '!from_clanset()' in body, fn
    assert '#define ENTRANCE     "/d/snow/square_w"' in s
    assert 'rs["hall"]->set("exits/out", "/d/snow/square");' in s


def test_three_room_templates():
    for f, short, base in (('clan_hall', '大廳', 'ROOM'), ('clan_herb', '藥舖', 'HERB'),
                           ('clan_store', '庫房', 'ROOM')):
        s = read('d/snow/%s.c' % f)
        assert 'inherit %s;' % base in s, f
        assert 'set("short", "%s");' % short in s, f
        assert '#include "/d/snow/clan_room.h"' in s, f
        assert 'set("no_recall", 1);' in s and 'set("no_fight", 1);' in s, f
        assert 'no_magic' not in s, f
        assert 'set("exits"' not in s and 'replace_program' not in s, f
        # 房間敘述不寫指令
        assert 'checkin' not in s.split('LONG')[1], f
    h = read('d/snow/clan_room.h')
    assert 'int receive_object' in h and 'query("clan_name")' in h


def test_entrance_hidden():
    s = read('d/snow/square_w.c')
    assert 'replace_program' not in s
    assert 'wizardp(me) && !present("clan symbol", me)' in s
    assert 'checkin' not in s.split('LONG')[1]


def test_symbol():
    s = read('obj/clan_symbol.c')
    assert 'add_action("do_checkin", "checkin");' in s
    assert 'CLAN_D->watch_revive(environment());' in s
    assert 'CLAN_D->settle(environment())' in s


def test_accept_and_establish_closed_but_kept():
    s = read('cmds/std/ccmd.c')
    assert '#define ACCEPT_OPEN 0' in s and 'if( !ACCEPT_OPEN )' in s
    assert 'who->set("clan/clan_level", 1);' in s     # 原本的收人程式還在
    s = read('cmds/std/cestablish.c')
    assert '#define ESTABLISH_OPEN 0' in s and 'if( !ESTABLISH_OPEN )' in s
    assert 'input_to("get_clan_name", me);' in s


def test_hall_pot_and_restock():
    assert 'set("objects", ([ "/d/snow/obj/pot" : 1 ]));' in read('d/snow/clan_hall.c')
    h = read('d/snow/clan_room.h')
    assert 'this_object()->restock();' in h
    assert 'heat_firewood' not in h     # 房間不會清空，地上不另放松柴


def test_store_goods():
    s = read('d/snow/clan_store.c')
    for f, n in (('/custom/item/scroll/blank', 5000), ('/obj/alchemist/heat_firewood', 5000),
                 ('/obj/alchemist/heat_furnace', 20), ('/obj/food/manto', 300),
                 ('/obj/alchemist/heat_reactor', 100)):
        assert '"%s",' % f in s and ' %d }' % n in s, f
        assert (MUD / (f.lstrip('/') + '.c')).exists(), f
    assert 'add_action("do_list", "list");' in s and 'add_action("do_buy", "buy");' in s


def test_arena_and_layout():
    s = read('d/snow/clan_arena.c')
    assert 'set("short", "演武場");' in s and 'set("no_recall", 1);' in s
    assert '"/custom/zhenwu/npc/target_stake" : 4' in s
    assert 'no_fight' not in s and 'no_magic' not in s     # 要能打木樁；其他法術照常
    d = read('daemon/misc/clan_d.c')
    for k in ('herb_n', 'herb_s', 'herb_w', 'arena_n', 'arena_e', 'arena_s'):
        assert '"%s"' % k in d, k
    assert '({ "hall",  "east",  "arena" })' in d and '({ "hall",  "west",  "herb"  })' in d


def test_recall_blocked_both_ways():
    s = read('daemon/skill/mao-shan_mysticism.c')
    assert 'environment(me)->query("no_recall")' in s
    assert 'room->query("no_magic") || room->query("no_recall")' in s


def test_daemon_reload_keeps_rooms():
    s = read('daemon/misc/clan_d.c')
    assert 'adopt_rooms();' in s and 'children(file)' in s
    assert 'rs[key]->set("clan_room_key", key);' in s


def test_reconnect_to_template_redirects():
    # 斷線重連只記得範本檔名，範本要把人送回自己幫派的複本，不然會卡在最後樂園。
    h = read('d/snow/clan_room.h')
    # 範本不能擋人：存成起點的人上線時進不了，會被直接請下線。
    assert '!clonep()' in h and 'send_to_copy(me);' in h
    assert 'ob->move("/d/snow/square_w")' in h
    assert '"/daemon/misc/clan_d"->query_room(clan, key)' in h


def test_hall_startroom_and_board():
    hall = read('d/snow/clan_hall.c')
    assert 'set("valid_startroom", 1);' in hall and 'inherit INN' not in hall
    b = read('daemon/board/clan_board.c')
    assert 'inherit BULLETIN_BOARD;' in b and '"幫派佈告欄"' in b and 'set("capacity", 50);' in b
    d = read('daemon/misc/clan_d.c')
    assert '"clan_" + (idx + 1)' in d and 'hang_board(name, rs["hall"]);' in d
