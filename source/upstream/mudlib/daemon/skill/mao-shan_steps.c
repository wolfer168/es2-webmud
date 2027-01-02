/*---
description: 茅山步法（mao-shan steps）。茅山三觀（幻霧觀、隱風觀、靈雲觀）共通的閃躲步法，
             幫靈雲觀書庫的張正弦整理書架、摔一跤悟出來的（舊站 japentery〈茅山+茅山步法〉）。
             閃避機率照 ES2 原本公式，沒有特技（舊站「特殊能力：無、能力提昇：無」）。
             設計見專案設計頁 sanyan/design/index.html 六之一（使用者確認，2027-01-02）、docs/AREA_SANYAN.md。
---*/
#include <ansi.h>
inherit SKILL;

/* 閃避敘述：接在對方出招敘述後面，只有閃過時才出現。$N 是出招的人，$n 是閃避的人。
 * 第一句呼應摔一跤學會的來歷。 */
string *dodge_actions = ({
    "$n踉蹌一步似要跌倒﹐卻順勢滾了開去﹐$N這一招落了個空",
    "$n腳踏七星方位﹐身形一晃斜斜滑開﹐$N這一擊擦身而過",
    "$n袍袖一拂﹐借勢退開三尺﹐輕飄飄落在$N身側",
    "$n足尖點地﹐繞著$N轉了半個圈子﹐$N回身再找時已撲了個空",
    "$n一低頭從$N臂下鑽過﹐腳下步法毫不停滯﹐早已站在三步之外",
});

private void create()
{
    seteuid(getuid());
    DAEMON_D->register_skill_daemon("mao-shan steps");
    setup();
}

int valid_enable(string usage)
{
    return usage == "dodge";
}

/* 學習條件：茅山派（幻霧觀、隱風觀、靈雲觀）。茅山法術 6 以上是張正弦傳授時才看（舊站「茅山法術 >5」）。 */
int valid_learn(object me)
{
    if( member_array(me->query("custom_faction"),
        ({ "mao-shan.fog", "mao-shan.wind", "mao-shan.cloud" })) < 0 )
        return notify_fail("你不是茅山弟子﹐無法修練茅山步法。\n");
    return 1;
}

// 學成：照一般門檻累積到 10 級時 gain，直接練成 10 級。
int query_entry_level() { return 10; }

void skill_completed(object me, string sk)
{
    tell_object(me, HIY "你終於練成了茅山步法。\n" NOR);
}

/* 每級獎勵（學成那一級起）：武術造詣 等級 × 10；41 級起武學之道 (等級 - 40) × 10。 */
void skill_advanced(object me, string sk)
{
    int lv;

    if( !userp(me) ) return;
    lv = me->query_skill("mao-shan steps", 1);
    if( lv < 10 ) return;
    me->gain_score("martial art", lv * 10);
    if( lv > 40 ) me->gain_score("martial mastery", (lv - 40) * 10);
}

/* 閃避機率照 ES2 原本的公式，身法只提供有效閃避值；這裡先選好一句閃避敘述交給出招的一方。 */
int dodge_using(object me, int ability, int strength, object from)
{
    object attacker;

    if( objectp(me) && objectp(from) ) {
        attacker = from;
        if( !from->is_character()
        &&  objectp(environment(from)) && environment(from)->is_character() )
            attacker = environment(from);

        if( attacker->is_character() && attacker != me )
            attacker->set_temp("defend_message",
                dodge_actions[random(sizeof(dodge_actions))]);
    }

    return me->query_skill("dodge");
}
