from pathlib import Path

PILL = Path(__file__).resolve().parents[1] / 'source' / 'upstream' / 'mudlib' / 'custom' / 'item' / 'pill'


def test_providence_pill():
    s = (PILL / 'providence_pill.c').read_text(encoding='utf-8')
    assert 'roll < 40' in s and 'roll < 70' in s            # 40% 氣、30% 精、30% 神
    assert 'heal_stat("kee", 10)' in s and 'heal_stat("gin", 20)' in s and 'heal_stat("sen", 10)' in s
    assert '你感到一股清涼氣息自丹田流淌全身。' in s


def test_chaos_pill_covers_all_eight_attrs():
    s = (PILL / 'chaos_pill.c').read_text(encoding='utf-8')
    for a in ('str', 'cor', 'int', 'spi', 'cps', 'dex', 'con', 'wis'):
        assert '"%s"' % a in s
    for n in ('膂力', '膽識', '悟性', '靈性', '定力', '機敏', '根骨', '慧根'):
        assert n in s
