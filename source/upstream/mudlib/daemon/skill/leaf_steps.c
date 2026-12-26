/*---
description: 落葉身法（leaf steps）。天月庵的閃躲步法，輕、飄、隨風；沒有特殊能力。
             舊站只留下名稱與代碼（天月庵弟子 poly 的技能表），閃避敘述新寫。
             設計見 docs/martial_arts/天月庵_門派設計.md（使用者定案，2026-12-26）。
---*/
#include <ansi.h>

inherit SKILL;

/* 閃避敘述：接在對方出招敘述後面，只有閃過時才出現。
 * $N 是出招的人，$n 是閃避的人。 */
string *dodge_actions = ({
    "$n身子隨風一飄﹐斜斜盪開半步﹐$N這招撲了個空",
    "$n足下輕輕一點﹐整個人往後飄出數尺﹐避開了這一招",
    "$n側身讓過來勢﹐衣袂一翻已轉到$N的身後",
    "$n腰肢一擰﹐貼著$N的來勢打了個旋﹐輕輕巧巧地落在一旁",
    "$n身形忽高忽低﹐像片枯葉在風裡打轉﹐$N怎麼也碰不著",
    "$n不閃不避﹐只將身子微微一沉﹐$N的攻勢便從頭頂掠過",
});

private void create()
{
    seteuid(getuid());
    DAEMON_D->register_skill_daemon("leaf steps");
    setup();
}

int valid_enable(string usage)
{
    return usage == "dodge";
}

int valid_learn(object me)
{
    if( userp(me) && me->query("custom_faction") != "bonze.moon" )
        return notify_fail("你不是天月庵弟子﹐落葉身法的訣竅你參不透。\n");
    return 1;
}

// 練成 10 級。
int query_entry_level() { return 10; }

void skill_completed(object me, string sk)
{
    tell_object(me, HIY "你練成了落葉身法。\n" NOR);
}

/* 每級獎勵（超過練成等級才給）：武術造詣 等級 × 10；41 級起武學之道 (等級 - 40) × 10。 */
void skill_advanced(object me, string sk)
{
    int lv;

    if( !userp(me) ) return;
    lv = me->query_skill("leaf steps", 1);
    if( lv <= 10 ) return;
    me->gain_score("martial art", lv * 10);
    if( lv > 40 ) me->gain_score("martial mastery", (lv - 40) * 10);
}

/* 閃避機率照 ES2 原本的公式，步法只提供有效閃躲值；這裡先選好一句閃避敘述。 */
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
