"""迷羅香：點香（人人可點、一房一炷、8～10 次每 3 tick）與迷羅香法的祝禱、進階點香、解疲勞。
設計：docs/martial_arts/寶蓮寺_門派設計.md「迷羅香」（使用者定案，2026-12-26）。"""
from pathlib import Path

ML = Path(__file__).resolve().parents[1] / "source/upstream/mudlib"


def _read(p):
    return (ML / p).read_text(encoding="utf-8")


def test_incense_item():
    s = _read("d/swaylan/temple/npc/obj/incense.c")
    assert 'set_name("迷羅香", ({ "milo incense", "incense" }))' in s
    assert 'set("base_value", 1500)' in s                 # 十五兩一炷
    assert 'inherit COMBINED_ITEM;' in s                    # 可堆疊（2026-12-29）
    assert 'add_action("do_light", "light")' in s
    assert 'add_action("do_pray", "pray")' in s
    a = _read("d/swaylan/temple/npc/abbot.c")
    assert '"/d/swaylan/temple/npc/obj/incense"' in a


def test_light_rules():
    s = _read("daemon/skill/incense_magic.c")
    assert "BASE_HEAL       5" in s
    assert 'query_skill("absorption", 1) / 25' in s
    assert "heal += sk / 10" in s
    assert "8 + random(3)" in s
    assert "PULSE_TICKS     3" in s
    assert "ADV_COST        180" in s
    assert "LIGHT_MIN       10000" in s                   # 點香條件：禪定一萬
    assert 'query_score("cultivation") < LIGHT_MIN' in s
    assert "burning_incense(env)" in s                    # 一房一炷
    assert 'function_exists("arena_defeat", env)' in s    # 擂台不能點
    assert "if( !userp(who)" in s                         # 只補玩家


def test_fatigue_relief_table():
    # 照 incense_magic.c 的 fatigue_relief()：140～159 解 2、160～179 解 3、180～199 解 4、200 解 5
    def relief(sk):
        if sk < 140:
            return 0
        if sk >= 200:
            return 5
        return 2 + (sk - 140) // 20
    assert [relief(x) for x in (139, 140, 159, 160, 179, 180, 199, 200)] == [0, 2, 2, 3, 3, 4, 4, 5]
    s = _read("daemon/skill/incense_magic.c")
    assert "return 2 + (sk - FATIGUE_LEVEL) / 20;" in s
    assert "FATIGUE_LEVEL   140" in s


def test_prayer_uses_wisdom_and_own_formula():
    s = _read("daemon/skill/incense_magic.c")
    assert "return wis * random(wis);" in s
    assert 'improve_skill_exact("incense magic", prayer_gain(me))' in s
    # 讀書共用的悟性公式不動
    assert "gain = intellect * random(intellect);" in _read("feature/study.c")


def test_help_and_chinese():
    assert (ML / "docs/help/incense_magic.txt").exists()
    assert '"incense magic":"迷羅香法"' in (ML / "data/chinese.o").read_text(encoding="utf-8")
    # 三選二法門寫在 help bonze.adv，不放在兩派的門派說明（使用者指示，2026-12-26）
    assert "help incense magic" in _read("docs/help/bonze.adv.txt")
    for f in ("bonze.kind.txt", "bonze.moon.txt"):
        assert "incense magic" not in _read("docs/help/" + f)
        assert "help bonze.adv" in _read("docs/help/" + f)
