"""盜賊專用指令 peek（docs/PEEK.md）。"""
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
MUD = ROOT / "source/upstream/mudlib"
SRC = (MUD / "cmds/std/peek.c").read_text(encoding="utf-8")


def test_thief_only_and_wizards_protected():
    assert 'me->query_class() != "thief" && !wizardp(me)' in SRC
    assert 'wizardp(victim) && !wizardp(me)' in SRC


def test_hidden_target_cannot_be_peeked():
    assert '!victim->visible(me)' in SRC


def test_peek_ability_uses_raw_attributes():
    assert 'me->gain_score("peek ability", random(me->query_attr("cor", 1))' in SRC
    assert '+ random(me->query_attr("int", 1)) * 2);' in SRC


def test_help_file_is_shared_and_listed_in_both_factions():
    assert '"/docs/help/peek.txt"' in SRC
    assert "偷窺伎倆（peek）" in (MUD / "docs/help/peek.txt").read_text(encoding="utf-8")
    for name in ("longye", "yin"):
        text = (MUD / f"docs/help/thief.{name}.txt").read_text(encoding="utf-8")
        assert "help peek" in text


def test_failed_peek_is_not_noticed_by_target():
    assert "似乎警惕心很高" in SRC
    assert "tell_object(victim" not in SRC


def test_equipped_and_carried_items_are_randomly_glimpsed():
    assert "n = random(sizeof(obs)) + 1;" in SRC
    assert "obs -= ({ ob });" in SRC
    assert "random(100) < 10 + skill / 2" in SRC


def test_fatigue_is_zero_or_one():
    assert 'if( random(2) ) me->supplement_stat("fatigue", 1);' in SRC


def test_help_berserk_shows_skill_file():
    """help 會先找到 berserk 指令，所以指令的 help() 要直接顯示技能說明檔（使用者同意，2027-01-03）。"""
    src = (MUD / "cmds/std/berserk.c").read_text(encoding="utf-8")
    assert 'int help(object me)' in src and 'read_file("/docs/help/berserk.txt")' in src
    assert "狂擊亂鬥（berserk）" in (MUD / "docs/help/berserk.txt").read_text(encoding="utf-8")
