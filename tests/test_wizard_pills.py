from pathlib import Path

PILL = Path(__file__).resolve().parents[1] / 'source' / 'upstream' / 'mudlib' / 'custom' / 'item' / 'pill'


def test_providence_pill():
    s = (PILL / 'providence_pill.c').read_text(encoding='utf-8')
    assert 'roll < 40' in s and 'roll < 70' in s            # 40% 氣、30% 精、30% 神
    # 永久提高上限（使用者定案，2026-12-04）
    assert 'set_stat_maximum("kee", me->query_stat_maximum("kee") + 10)' in s
    assert 'set_stat_maximum("gin", me->query_stat_maximum("gin") + 20)' in s
    assert 'set_stat_maximum("sen", me->query_stat_maximum("sen") + 10)' in s
    assert '你感到一股清涼氣息自丹田流淌全身。' in s


def test_chaos_pill_covers_all_eight_attrs():
    s = (PILL / 'chaos_pill.c').read_text(encoding='utf-8')
    for a in ('str', 'cor', 'int', 'spi', 'cps', 'dex', 'con', 'wis'):
        assert '"%s"' % a in s
    for n in ('膂力', '膽識', '悟性', '靈性', '定力', '機敏', '根骨', '慧根'):
        assert n in s


def test_players_cannot_drop_or_give_but_wizards_can():
    for f in ('providence_pill.c', 'chaos_pill.c'):
        s = (PILL / f).read_text(encoding='utf-8')
        assert 'userp(env) && !wizardp(env)' in s and 'set("no_drop"' in s, f


def test_guildhall_shop():
    mud = PILL.parents[2]
    assert '/custom/wizroom/npc/pill_boy' in (mud / 'adm' / 'guild' / 'guildhall.c').read_text(encoding='utf-8')
    s = (mud / 'custom' / 'wizroom' / 'npc' / 'pill_boy.c').read_text(encoding='utf-8')
    assert '/custom/item/pill/providence_pill' in s and '/custom/item/pill/chaos_pill' in s
    assert 'no_fight' not in s   # buy 指令遇到 no_fight 的對象會回「什麼??」，不能設
