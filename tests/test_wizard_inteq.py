"""巫師 inteq 指令：一袋加悟性的裝備（使用者指示，2027-01-01）。"""
from pathlib import Path
import re

MUD = Path(__file__).resolve().parents[1] / "source/upstream/mudlib"
SRC = (MUD / "cmds/arch/inteq.c").read_text(encoding="utf-8")


def test_items_exist_and_add_int():
    paths = dict(re.findall(r'^#define (\w+)\s+"(/[^"]+)"', SRC, re.M))
    assert len(paths) == 11
    for name, p in paths.items():
        f = MUD / (p[1:] + ".c")
        assert f.is_file(), p
        if name not in ("BAG", "CLOTH", "SWORD", "BOOTS", "BRACERS", "LEGGINGS"):
            text = f.read_text(encoding="utf-8")
            assert re.search(r'"int":\s*[1-9]', text), p
            assert "F_UNIQUE" not in text and "query_race" not in text, p


def test_prefix_and_permission():
    assert SRC.count('"prefix": "無腸"') == 2
    assert "SECURED_ARCH_COMMAND" in SRC


def test_one_item_per_body_part():
    paths = dict(re.findall(r'^#define (\w+)\s+"(/[^"]+)"', SRC, re.M))
    items = re.search(r"ITEMS = \(\{(.*?)\}\)", SRC, re.S).group(1).replace("\n", " ").split(",")
    worn = [i.strip() for i in items if i.strip() != "SWORD"]
    parts = [re.search(r'"wear_as",\s*"(\w+)"', (MUD / (paths[i][1:] + ".c")).read_text(encoding="utf-8")).group(1)
             for i in worn]
    assert sorted(parts) == sorted(["armor", "cloth", "feet_eq", "finger_eq", "hand_eq",
                                    "head_eq", "leg_eq", "neck_eq", "waist_eq"])
