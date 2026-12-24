// 杞庸步法（chi-yung steps）。白象寺的身法，只用在閃躲。
// 設計見 docs/martial_arts/白象寺_門派設計.md 第五節（使用者定案，2026-12-24）。
// 練成 10 級；沒有特殊能力。上限：善想禪要 + 10（佛武雙修，見 wele_cap.h）。
#include <ansi.h>
inherit SKILL;

#define WELE_ART_KEY    "chi-yung steps"
#define WELE_ART_NAME   "杞庸步法"
#include "/daemon/skill/wele_cap.h"

/* 閃避敘述：接在對方出招敘述後面，只有閃過時才出現。$N 是出招的人，$n 是閃避的人。 */
string *dodge_actions = ({
    "$n足下似動未動﹐身形卻已橫移三尺﹐$N這一招落了個空",
    "$n腳尖點地向後一飄﹐僧袍下擺微微一揚﹐已讓開了$N的來勢",
    "$n雙手合十原地一轉﹐竟從$N的招式縫隙裡轉了出去",
    "$n上身紋絲不動﹐腳下一錯一滑﹐$N只覺眼前一花撲了個空",
});

private void create()
{
    seteuid(getuid());
    DAEMON_D->register_skill_daemon("chi-yung steps");
    setup();
}

int valid_enable(string usage)
{
    return usage == "dodge";
}

int valid_learn(object me)
{
    if( userp(me) && me->query("custom_faction") != "bonze.wele" )
        return notify_fail("你不是白象寺弟子﹐杞庸步法的步子你踩不來。\n");
    return 1;
}

int query_entry_level() { return 10; }

void skill_completed(object me, string sk)
{
    tell_object(me, HIY "你終於練成了杞庸步法。\n" NOR);
}

/* 每級獎勵（超過學成等級才給）：武術造詣 等級 × 10；41 級起武學之道 (等級 - 40) × 10。 */
void skill_advanced(object me, string sk)
{
    int lv;

    if( !userp(me) ) return;
    lv = me->query_skill("chi-yung steps", 1);
    if( lv <= 10 ) return;
    me->gain_score("martial art", lv * 10);
    if( lv > 40 ) me->gain_score("martial mastery", (lv - 40) * 10);
}

int dodge_using(object me, int ability, int strength, object from)
{
    object attacker;

    if( objectp(me) && objectp(from) ) {
        attacker = from;
        if( !from->is_character()
        &&  objectp(environment(from)) && environment(from)->is_character() )
            attacker = environment(from);
        if( attacker->is_character() && attacker != me )
            attacker->set_temp("defend_message", dodge_actions[random(sizeof(dodge_actions))]);
    }
    return me->query_skill("dodge");
}
