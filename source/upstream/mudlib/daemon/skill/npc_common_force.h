/*---
description: 沒門派 NPC 的通用內功共用寫法（使用者指示，2027-01-02）。
             各職業一套：rough-force（武者）、wildfox-force（盜賊）、
             nurture-force（書生、和尚）、focus-force（方士、道士）。
             引用前先定義 FORCE_ID、FORCE_NAME、FORCE_DESC、GIN_PER、KEE_PER、SEN_PER。
             目前只有 NPC 會，玩家無從學起；由 /daemon/misc/npc_skill.c 依職業自動學會，
             精氣神由 /daemon/misc/npc_power.c 照 npc_stat_bonus() 一次加上。
             設計見 docs/martial_arts/共通_NPC通用內功.md。
---*/
#include <ansi.h>

inherit "/std/martial_art";

private void create()
{
    seteuid(getuid());

    art_id    = FORCE_ID;
    art_name  = FORCE_NAME;
    art_usage = "force";
    art_desc  = FORCE_DESC;

    art_entry = 1;

    ma_coef  = 10;
    mm_start = 30;
    mm_minus = 29;
    mm_coef  = 10;

    DAEMON_D->register_skill_daemon(FORCE_ID);
    setup();
}

/* 沒有師父傳授，玩家學不到。 */
int valid_learn(object me)
{
    return notify_fail("這套野路子吐納沒有師父，沒人能教你。\n");
}

/* 內功不會拿來出招。 */
void attack_using(object me, object opponent, object weapon) { }

varargs int exert_function(object me, string func, object target)
{
    return notify_fail(FORCE_NAME + "沒有這種功能。\n");
}

/* NPC 不經過一級一級的修練，依內功等級一次算出應得的精、氣、神上限。傳回 ({ 精, 氣, 神 })。 */
int *npc_stat_bonus(int lv)
{
    if( lv < 1 ) return ({ 0, 0, 0 });
    return ({ lv * GIN_PER, lv * KEE_PER, lv * SEN_PER });
}
