import re
from pathlib import Path

# 天師四破雙修：天師派道士向太乙金身祈願，隨機領悟其他三破之一（使用者定案，2027-01-02；
# docs/martial_arts/天師道法_四破雙修.md）。
ROOT = Path(__file__).resolve().parents[1]
MUD = ROOT / 'source' / 'upstream' / 'mudlib'


def read(p):
    return re.sub(r'\x1b\[[0-9;]*m', '', (MUD / p).read_text(encoding='utf-8'))


def test_pray_conditions():
    s = read('d/taiyi/obj/golden_body.c')
    assert 'add_action("do_pray", "pray");' in s
    assert '#define DUAL_LEVEL      30' in s
    for f, sk in (('fire', 'fire'), ('freeze', 'freeze'), ('storm', 'storm'), ('thunder', 'thunder')):
        assert '"taoist.%s"' % f in s and '"taoism-%s"' % sk in s
    assert '#define DUAL_MERIT      3000' in s and 'me->query_score("chin_war") < DUAL_MERIT' in s
    assert '!at_cap(me, "spells") || !at_cap(me, "force")' in s and '!at_cap(me, own)' in s
    assert 'me->query_skill(sk, 1) >= me->restored_skill_cap(sk)' in s
    # 一人只有一次，扣掉本門與已會的
    assert 'if( me->query(SECOND_SCHOOL) )' in s
    assert 'if( sk != own && me->query_skill(sk, 1) <= 0 ) pool += ({ sk });' in s
    assert 'sk = pool[random(sizeof(pool))];' in s
    assert '祈求 (pray)' in s


def test_help_mentions_dual():
    for sk in ('fire', 'freeze', 'storm', 'thunder'):
        assert 'pray golden body' in read('docs/help/taoism-%s.txt' % sk)
        assert '四破雙修：' in read('docs/help/taoist.%s.txt' % sk)
    assert (ROOT / 'docs/martial_arts/天師道法_四破雙修.md').exists()
