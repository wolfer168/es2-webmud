"""移動題了字的包包、或從包包裡拿放東西時，敘述一併帶出籤牌名稱（使用者指示，2027-01-01）。"""
from pathlib import Path

MUD = Path(__file__).resolve().parents[1] / "source/upstream/mudlib"
INC = '#include "/custom/item/bag_name.h"'


def read(path):
    src = (MUD / path).read_text(encoding="utf-8")
    assert INC in src, path
    return src


def test_helper_reads_label():
    src = (MUD / "custom/item/bag_name.h").read_text(encoding="utf-8")
    assert 'ob->query("bag_label")' in src
    assert '" [ " + label + " ]"' in src


def test_move_commands_show_label():
    get = read("cmds/std/get.c")
    assert '"從" + bag_name(from_ob) + "中拿出"' in get
    assert 'obj->query("unit"), bag_name(obj)' in get
    assert read("cmds/std/put.c").count("bag_name(obj), bag_name(dest)") == 3
    assert 'obj->query("unit"), bag_name(obj)' in read("cmds/std/drop.c")
    assert '$N交給$n一" + item->query("unit") + bag_name(item)' in read("cmds/std/give.c")


def test_home_chest_shows_label():
    src = read("custom/home/obj/storage_chest.c")
    assert '"name" : bag_name(ob)' in src
    assert '收進私人儲物箱' in src and '取出了" + bag_name(ob)' in src
