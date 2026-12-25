import re
from pathlib import Path
ROOT = Path(__file__).resolve().parents[1]
MUD = ROOT / "source/upstream/mudlib"
BASE = MUD / "feature/npc/dummy.c"
DUMMIES = [
    MUD / "custom/zhenwu/npc/target_stake.c",
    MUD / "d/swaylan/lunmay/npc/stake.c",
    MUD / "d/npc/stone_lion.c",
    MUD / "d/qiaoyin_east/npc/stone_stake.c",
    MUD / "custom/wizroom/w/windstory/obj/stone_stake.c",
]

def base(): return BASE.read_text(encoding="utf-8")

def test_level_20():
    for p in DUMMIES:
        assert "set_level(20);" in p.read_text(encoding="utf-8"), p

def test_all_dummies_use_shared_base():
    # 所有假人類 NPC（木樁、石獅子）都繼承共用基底，不各自複製一份覆寫。
    for p in DUMMIES:
        s = p.read_text(encoding="utf-8")
        assert 'inherit "/feature/npc/dummy";' in s, p
        assert "inherit F_VILLAGER" not in s, p
        assert "void die()" not in s, p

def test_no_other_training_dummy_npc_outside_base():
    # 任何設了 training_dummy 的 NPC 檔，都必須是共用基底或繼承它的檔案。
    for p in MUD.rglob("*.c"):
        s = p.read_text(encoding="utf-8", errors="ignore")
        if p != BASE and re.search(r'^\s*set\("training_dummy", 1\);', s, re.M):
            assert 'inherit "/feature/npc/dummy";' in s, p

def test_never_retaliates():
    s = base(); assert "void fight_ob(object ob) { }" in s; assert "void kill_ob(object ob) { }" in s

def test_always_hittable():
    s = base()
    assert "int defend(int ability, int strength, object from) { return 0; }" in s
    assert "int absorb(int ability, int strength, object from) { return 0; }" in s

def test_no_real_damage():
    s = base(); b = s.split("varargs int receive_damage", 1)[1].split("/* 無生命體", 1)[0]
    assert "consume_stat" not in b and "damage_stat" not in b and "return damage;" in b

def test_no_life_phenomena():
    s = base()
    for sig in ("varargs void unconcious(string reason) { }", "varargs void revive(int quiet) { }",
                "void die() { }", "static void heart_beat() { set_heart_beat(0); }",
                "varargs int consume_stat(string type, int damage, object who) { return 0; }",
                "varargs int damage_stat(string type, int damage, object who) { return 0; }"):
        assert sig in s, sig
    assert "set_heart_beat(0);" in s.split("void setup()", 1)[1].split("}", 1)[0]

def test_dummy_immune_to_conditions():
    s = (MUD / "feature/char/condition.c").read_text(encoding="utf-8")
    b = s.split("set_condition(string cnd, mixed info)", 1)[1].split("conditions[cnd] = info", 1)[0]
    assert 'this_object()->query("training_dummy")' in b and "return;" in b

def test_single_base_only():
    # 只能有一份假人基底，不再另寫 /inherit/dummy.c。
    assert not (MUD / "inherit/dummy.c").exists()
    for p in MUD.rglob("*.c"):
        assert 'inherit "/inherit/dummy"' not in p.read_text(encoding="utf-8", errors="ignore"), p

def test_backstab_cannot_make_dummy_strike():
    # 偷襲被察覺時指令會直接叫目標出手，假人的 attack() 必須什麼都不做。
    assert "varargs int attack(object opponent) { return 0; }" in base()

def test_no_awareness_and_no_hp_report():
    s = base()
    for case in ('"awarness"', '"defense"', '"wittiness"'):
        assert f"case {case}:" in s
    assert 'if( what == "gin" ) return 0;' in s
    assert 'if( what == "kee" ) return 0;' in s

def test_poison_message_skipped_for_dummy():
    # 中毒敘述在 set_condition() 之前就印出，所以毒的程式要先擋下假人。
    for f in ("custom/condition/weapon_poison.c", "daemon/condition/blue_venom.c"):
        body = (MUD / f).read_text(encoding="utf-8").split("void poison(object me, object from)", 1)[1]
        before = body.split("tell_object(", 1)[0]
        assert 'if( me->query("training_dummy") ) return;' in before, f
    gnaw = (MUD / "daemon/race/blackteeth/gnaw.c").read_text(encoding="utf-8")
    assert 'if (roll < ratio && !victim->query("training_dummy")) {' in gnaw
