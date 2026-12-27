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


def test_quest_common_rules():
    h = _read("d/npc/bonze_adv.h")
    assert 'case "bonze.moon": return ({ "moon magic", "moon whip", "leaf steps" });' in h
    assert 'case "bonze.kind": return ({ "kindness magic", "vajra staff" });' in h
    assert "me->restored_skill_cap(s)" in h                 # 天賦上限
    assert "adv_count(me) >= 2" in h                        # 三選二
    for f in ("d/swaylan/temple/npc/abbot.c", "d/qiaoyin/npc/wu_yu_nun.c", "d/oldpine/npc/da_guan.c"):
        s = _read(f)
        assert '#include "/d/npc/bonze_adv.h"' in s and "void relay_say(object who, string msg)" in s
        assert 'set("no_slave", 1);' in s
        # 進房間自動開口（不必 ask）
        assert "_greet(" in s[s.index("void init()"):]


def test_quest_npcs_and_items():
    lackey = _read("d/qiaoyin/npc/wounded_lackey.c")
    assert "int quest_mercy(object me)" in lackey and 'set("no_slave", 1);' in lackey
    assert '"bonze_adv/mercy_magic") == 1 && function_exists("quest_mercy", target)' in _read("daemon/skill/mercy_magic.c")
    assert '__DIR__"npc/wounded_lackey"' in _read("d/qiaoyin/highway.c")
    boy = _read("d/oldpine/npc/liao_chen.c")
    assert 'set_name("了塵", ({ "novice liao-chen", "novice", "liao-chen", "liao chen" }));' in boy
    assert '__DIR__"npc/liao_chen"' in _read("d/oldpine/reeds_exit.c")
    for i, f in enumerate(["reeds", "reeds2", "reeds3", "reeds4", "reeds5", "reeds_exit"], 1):
        assert f"#define REEDS_STEP {i}" in _read(f"d/oldpine/{f}.c")
    # 香材接了任務才找得到
    for room, verb in (("d/oldpine/entrance.c", "scrape"), ("d/swaylan/temple/side_hall.c", "sweep"),
                       ("d/swaylan/old_ferry.c", "pull")):
        s = _read(room)
        assert f"({verb})" in s and 'me->query("bonze_adv/incense_magic") == 1' in s
    assert "prayer_line(round)" in _read("d/swaylan/temple/npc/obj/heart_incense.c")
