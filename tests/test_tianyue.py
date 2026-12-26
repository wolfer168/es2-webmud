"""天月庵（bonze.moon）本門：太陰秘法、太陰七損鞭、落葉身法、無慾師太收徒、禁酒。
設計：docs/martial_arts/天月庵_門派設計.md（使用者定案，2026-12-26）。"""
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
ML = ROOT / "source/upstream/mudlib"


def _read(p):
    return (ML / p).read_text(encoding="utf-8")


def test_moon_magic_breaks_and_growth():
    s = _read("daemon/skill/moon_magic.c")
    for spell in ("first-break", "second-break", "third-break", "fourth-break"):
        assert f'case "{spell}"' in s
    assert "int query_entry_level() { return 5; }" in s
    assert 'advance_stat("gin", 1)' in s
    assert 'advance_stat("kee", 1)' in s
    assert 'advance_stat("sen", 4)' in s
    # 四破沒有等級門檻，未練成也能施法（使用者定案，2026-12-26）
    assert "BREAK_LEVEL" not in s and "火候未到" not in s and "尚未練成" not in s
    assert "BLESS_COST      30" in s and '"cultivation"' in s
    assert "STRIKE_SEN      10" in s
    # 公式（使用者定案，2026-12-26）
    assert '/ 3 + base_magic(me) / 12 + me->query_attr("wis") / 4' in s
    assert 'if( cnd == "moon_break3" ) amount *= 2;' in s
    assert 'base_magic(me) * me->query_skill("moon magic", 1) / 450' in s
    assert 'query_condition("moon_break1")' in s        # 用加持前的法術能力值
    assert "你練成了「太陰秘法」﹗" in s


def test_moon_break_conditions():
    c = _read("daemon/condition/moon_break.c")
    assert '"moon_break1": ({ "magic_ability", "spell" })' in c
    assert '"moon_break2": ({ "attack", "intimidate" })' in c
    assert '"moon_break3": ({ "awarness", "move" })' in c
    for i in (1, 2, 3):
        assert 'inherit "/daemon/condition/moon_break";' in _read(f"daemon/condition/moon_break{i}.c")


def test_moon_whip_and_leaf_steps():
    w = _read("daemon/skill/moon_whip.c")
    assert 'art_id    = "moon whip"' in w and 'art_usage = "whip"' in w
    assert w.count('"lvl"') == 7
    assert '"bonze.moon"' in w
    assert "你終於練成了太陰七損鞭。" in w
    assert "SAP_LEVEL   100" in w and "random(100) >= sk / 10" in w
    l = _read("daemon/skill/leaf_steps.c")
    assert 'usage == "dodge"' in l and '"bonze.moon"' in l
    assert "你練成了落葉身法。" in l


def test_master():
    s = _read("d/qiaoyin/npc/wu_yu_nun.c")
    assert '#define FACTION "bonze.moon"' in s
    assert 'set("no_slave", 1)' in s
    assert 'query("gender") != "female"' in s            # 只收女弟子
    for race in ("headless", "yaksa", "ashura", "yenhold", "blackteeth", "dingling"):
        assert f'"{race}"' in s
    assert '"wu-yu nun", "wu-yu", "wu yu", "nun"' in s
    assert "/d/qiaoyin/npc/obj/nun_robe" in s


def test_temperance():
    assert '"bonze.moon" })' in _read("daemon/condition/drunk.c")


def test_help_and_chinese():
    for f in ("bonze.moon.txt", "moon_magic.txt", "moon_whip.txt", "leaf_steps.txt"):
        assert (ML / "docs/help" / f).exists()
    d = _read("data/chinese.o")
    assert '"moon magic":"太陰秘法"' in d
    assert '"moon whip":"太陰七損鞭"' in d
    assert '"leaf steps":"落葉身法"' in d
    assert (ROOT / "docs/martial_arts/天月庵_門派設計.md").exists()
