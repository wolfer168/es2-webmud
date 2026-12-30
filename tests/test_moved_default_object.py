"""搬家後的舊物品仍讀得到原型（使用者同意，2026-12-30；docs/NPC_ITEM_PLACEMENT.md）。"""
from pathlib import Path

MUD = Path(__file__).resolve().parents[1] / 'source/upstream/mudlib'


def test_dbase_resolves_moved_default_object():
    s = (MUD / 'feature/dbase.c').read_text(encoding='utf-8')
    q = s[s.index('varargs mixed query ('):s.index('void delete(')]
    resolve = q.index('default_ob = MOVED_PATH_D->resolve(default_ob)')
    assert '!find_object(default_ob)' in q[:resolve]
    assert resolve < q.index('data = default_ob->query(prop, 1)')


def test_moved_table_reloads_when_file_changes():
    s = (MUD / 'adm/daemons/moved_pathd.c').read_text(encoding='utf-8')
    assert 'table_size = file_size(TABLE_FILE);' in s
    assert 'file_size(TABLE_FILE) != table_size' in s
