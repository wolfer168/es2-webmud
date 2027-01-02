/*---
description: 解牲技巧（butchery）。生活技能，雪嶺村獵戶傳授；用 process corpse 分解野獸屍體取肉剝皮。
             設計見 docs/AREA_XUESHAN.md「解牲技巧」（使用者定案，2027-01-01）。
             生活技能初始 0 級；120 級起每 10 級有（定力/2）% 機會加膂力或膽識（較低的一項，見 feature/char/skill.c）。
---*/
inherit SKILL;

private void create()
{
    seteuid(getuid());
    DAEMON_D->register_skill_daemon("butchery");
    setup();
}

/* 升級所需點數打五折：練滿 200 級共要累積 500 萬點（使用者指示，2027-01-01；原本一折、100 萬點）。
 * 捕魚技巧與解牲技巧一致。 */
int query_threshold_percent() { return 50; }

void skill_improved(object me, string skill)
{
    me->apply_restored_skill_progression(skill);
}
