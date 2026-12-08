# NPC 恢復丹藥共用機制（使用者指示，2026-12-08；設計見 docs/NPC_SELF_RECOVERY.md）
from pathlib import Path

MUD = Path(__file__).resolve().parents[1] / 'source/upstream/mudlib'


def read(p):
    return Path(p).read_text(encoding='utf-8')


def test_shared_mechanism_in_npc_base():
    s = read(MUD / 'std/char/npc.c')
    assert 'void set_recovery(int n)' in s
    assert '#define RECOVERY_RATIO      10' in s and '#define RECOVERY_DAMAGE     50' in s
    assert 'HIG "\\n$N急忙自懷中掏出一把丹藥，匆匆服下。\\n\\n" NOR' in s
    # 服丹要在系統處理昏倒、死亡（::heart_beat）之前
    hb = s[s.index('heart_beat()\n{\n    mapping schedule;'):]
    assert hb.index('take_recovery();') < hb.index('::heart_beat();')
    assert 'clear_statistic_flags();' in s and 'query_exhausted()' in s


def test_npcs_with_recovery():
    for f, n in [('snowkeep/npc/yu_tieshan.c', 4), ('swaylan/lunmay/npc/may_yin_fong.c', 4),
                 ('qiaoyin/npc/liuh_don_lu.c', 4), ('graveyard/npc/liuye_the_master_of_grimace.c', 6),
                 ('qiaoyin_east/npc/wu_dauton.c', 1), ('snowkeep/npc/yu_lan_jian_yi.c', 2),
                 ('swaylan/buxuan/npc/ro_yi.c', 4), ('fengcheng/npc/dong_fang_gu_ming.c', 4)]:
        s = read(MUD / 'd' / f)
        assert 'set_recovery(%d);' % n in s, f
        assert 'low_stat' not in s, f
