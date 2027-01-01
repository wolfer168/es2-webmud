"""巫師 lveq 指令：三袋升級裝備（使用者指示，2026-12-29）。"""
from pathlib import Path
import re

MUD = Path(__file__).resolve().parents[1] / "source/upstream/mudlib"
SRC = (MUD / "cmds/arch/lveq.c").read_text(encoding="utf-8")


def test_every_item_file_exists():
    paths = re.findall(r'^#define \w+\s+"(/[^"]+)"', SRC, re.M)
    assert len(paths) == 12
    for p in paths:
        assert (MUD / (p[1:] + ".c")).is_file(), p


def test_three_bags_of_nine():
    bags = re.findall(r'\(\{ "(\w+ EQ)", "(\S+?)", "(\S+?)",\s*\(\{ ([^}]*) \}\)', SRC)
    assert [b[:3] for b in bags] == [
        ("CON EQ", "太陽", "風波"), ("DEX EQ", "焦僥", "風波"), ("SPI EQ", "巫首", "羅漢")]
    assert all(len(b[3].split(",")) == 9 for b in bags)
    assert all(b[3].split(",")[-1].strip() == "NECKLACE" for b in bags)
    assert "SECURED_ARCH_COMMAND" in SRC


def test_suffix_only_with_zero():
    assert 'make_bag(SETS[i], arg == "0")' in SRC
    assert "full ? data[2] : 0" in SRC
