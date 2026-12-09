from pathlib import Path

MUD = Path(__file__).resolve().parents[1] / 'source' / 'upstream' / 'mudlib'


def read(p):
    return (MUD / p).read_text(encoding='utf-8')


def test_pawned_items_go_to_pawn_storage():
    # 典當倉庫與貨品倉庫分開（使用者定案，2026-12-09）。
    d = read('daemon/misc/hockshop_d.c')
    add = d[d.index('int add_pawned(object ob)'):]
    assert 'ob->move(query_pawn_storage())' in add
    q = d[d.index('object *query_pawned()'):]
    assert 'all_inventory(query_pawn_storage())' in q[:q.index('}')]


def test_daemon_adopts_old_storages_on_update():
    d = read('daemon/misc/hockshop_d.c')
    create = d[d.index('void create()'):]
    assert 'adopt_storages();' in create[:create.index('}')]
    adopt = d[d.index('void adopt_storages()\n{'):]
    assert 'children(STORAGE_FILE)' in adopt
    assert 'ob->move(pawn_storage)' in adopt


def test_retrieve_and_store_pawn():
    s = read('std/room/hockshop.c')
    r = s[s.index('int do_retrieve(string arg)'):]
    assert 'HOCKSHOP_D->query_pawn_storage()' in r[:r.index('value =')]
    st = s[s.index('int do_store(string arg)'):]
    assert 'arg == "pawn"' in st


def test_storage_look_is_grouped_and_chunked():
    s = read('std/room/hockshop_storage.c')
    look = s[s.index('varargs int do_look(object me, string arg)'):]
    assert '#define LOOK_CHUNK 6000' in s
    assert 'strlen(chunk) + strlen(line) > LOOK_CHUNK' in look
