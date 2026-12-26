"""寶蓮寺（bonze.kind）本門：善想禪法、佛化、大日金剛杖法、無想禪師收徒、禁酒。
設計：docs/martial_arts/寶蓮寺_門派設計.md（使用者定案，2026-12-26）。"""
from pathlib import Path

ML = Path(__file__).resolve().parents[1] / "source/upstream/mudlib"


def _read(p):
    return (ML / p).read_text(encoding="utf-8")


def test_kindness_magic_spells_and_growth():
    s = _read("daemon/skill/kindness_magic.c")
    for spell in ("gin-remedy", "kee-remedy", "sen-remedy", "hp-remedy"):
        assert f'case "{spell}"' in s
    assert "int query_entry_level() { return 5; }" in s
    assert "尚未練成" not in s          # 未練成也能施法，靠施法練上去（2026-12-26）
    assert 'advance_stat("gin", 1)' in s
    assert 'advance_stat("kee", 2)' in s
    assert 'advance_stat("sen", 3)' in s
    assert "你終於練成了善想禪法。" in s
    assert '"cultivation"' in s and "REMEDY_COST     30" in s
    assert 'function_exists("arena_defeat", env)' in s


def test_fohua():
    k = _read("daemon/skill/kindness_magic.c")
    assert "FOHUA_LEVEL     140" in k
    assert 'query_skill("absorption", 1)' in k          # 維持善想禪要等級個 tick
    assert "cost /= 2" in k                               # 禪定減半
    a = _read("daemon/skill/absorption.c")
    assert 'SKILL_D("kindness magic")->try_fohua(me)' in a
    c = _read("daemon/condition/fohua.c")
    assert 'set_temp("pending/hidden", HIDDEN)' in c


def test_vajra_staff():
    s = _read("daemon/skill/vajra_staff.c")
    assert 'art_id    = "vajra staff"' in s
    assert '"bonze.kind"' in s
    assert s.count('"lvl"') == 6
    assert "你終於練成了大日金剛杖法。" in s
    # 金剛護法：慧根 % 觸發；防禦與四屬性防禦 + 技能/10，離開戰鬥歸零（使用者定案，2026-12-26）
    assert 'random(100) >= me->query_attr("wis")' in s
    assert '"armor", "armor_vs_fire", "armor_vs_ice", "armor_vs_lightning", "armor_vs_wind"' in s
    assert "int n = sk / 10;" in s
    assert "!me->is_fighting()" in s
    assert "me->add_temp(GUARD_TEMP, n)" in s            # 每次觸發都疊加


def test_abbot_apprentice():
    s = _read("d/swaylan/temple/npc/abbot.c")
    assert '#define FACTION "bonze.kind"' in s
    assert 'set("no_slave", 1)' in s
    for race in ("headless", "yaksa", "ashura", "yenhold", "blackteeth", "dingling"):
        assert f'"{race}"' in s
    assert 'query("gender")' not in s                    # 男女都收
    assert "施主已心有所向﹐又何必來試探貧尼呢？" in s
    assert "酒能亂性﹐出家人沾不得。" in s


def test_temperance():
    s = _read("daemon/condition/drunk.c")
    assert '"bonze.wele", "bonze.kind"' in s


def test_help_and_chinese():
    for f in ("bonze.kind.txt", "kindness_magic.txt", "vajra_staff.txt"):
        assert (ML / "docs/help" / f).exists()
    d = _read("data/chinese.o")
    assert '"kindness magic":"善想禪法"' in d
    assert '"vajra staff":"大日金剛杖法"' in d
