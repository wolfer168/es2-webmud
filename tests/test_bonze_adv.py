"""和尚進階法門：大悲咒（mercy magic）、長生禪法（longevity magic）。
設計：docs/martial_arts/寶蓮寺_門派設計.md「大悲咒」「長生禪法」（使用者定案，2026-12-27）。"""
from pathlib import Path

ML = Path(__file__).resolve().parents[1] / "source/upstream/mudlib"


def _read(p):
    return (ML / p).read_text(encoding="utf-8")


def test_mercy_formula_and_cost():
    s = _read("daemon/skill/mercy_magic.c")
    assert 'if( stat == "HP" ) n = ab / 20 + sk / 10;' in s
    assert "else n = ab / 5 + sk / 4;" in s
    assert "MERCY_COST      30" in s
    assert 'query_condition("fohua") ? MERCY_COST / 2 : MERCY_COST' in s
    assert "int query_entry_level() { return 1; }" in s
    assert 'function_exists("arena_defeat", env)' in s


def test_longevity_rules():
    s = _read("daemon/skill/longevity_magic.c")
    assert 'if( spell == "renew" ) return sk + ab / 8;' in s
    assert "return sk + ab / 4;" in s
    assert "HEAL_COST       5" in s
    assert "PEACE_COST      30" in s                       # 止鬥禪定 30（使用者定案，2026-12-27）
    assert "if( !userp(target)" in s                       # 只能連結玩家
    link = s[s.index("int do_link"):s.index("int heal_amount")]
    assert "cultivation" not in link and "magic_gain(me);" in link   # 連結不扣禪定、照樣給點數
    assert 'random(100) >= me->query_attr("wis")' in s      # 止鬥成功率＝慧根 %
    assert "remove_all_killer()" in s


def test_conjure_forwarding_from_faction_magic():
    for f in ("daemon/skill/kindness_magic.c", "daemon/skill/moon_magic.c"):
        s = _read(f)
        assert 'string *ADV_MAGIC = ({ "mercy magic", "longevity magic" });' in s
        assert "if( (r = conjure_adv(me, spell, target)) >= 0 ) return r;" in s


def test_help_and_chinese():
    d = (ML / "data/chinese.o").read_text(encoding="utf-8")
    assert '"mercy magic":"大悲咒"' in d and '"longevity magic":"長生禪法"' in d
    assert (ML / "docs/help/mercy_magic.txt").exists()
    assert (ML / "docs/help/longevity_magic.txt").exists()
    adv = _read("docs/help/bonze.adv.txt")
    assert "help mercy_magic" in adv and "help longevity_magic" in adv
