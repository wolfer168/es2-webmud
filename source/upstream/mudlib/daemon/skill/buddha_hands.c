/*---
description: 千葉掌法（buddha hands，NEW 新版武功寫法）。白象寺的徒手掌法，也可 enable 在招架上。
             設計見 docs/martial_arts/白象寺_門派設計.md 第五節（使用者定案，2026-12-24）。
---*/
#include <ansi.h>
#include "/std/martial_art.h"

inherit "/std/martial_art";

#define WELE_ART_KEY    "buddha hands"
#define WELE_ART_NAME   "千葉掌法"
#include "/daemon/skill/wele_cap.h"

#define COUNTER_LEVEL   100     // 葉底藏花：幾級起

private void create()
{
    seteuid(getuid());

    art_id    = "buddha hands";
    art_name  = "千葉掌法";
    art_usage = "unarmed";
    art_desc  = "白象寺的徒手掌法，取山寺林中落葉、層層樹影的意象，"
                + "掌勢綿密而偏重守禦。也能用來空手招架。";
    art_bonus = 0;

    /* 比照黑山八卦掌，防守略高、傷害略低。 */
    moves = ({
        ([ "name": "貝葉初展", "lvl": 0,  "attack": 6, "defense": 5, "force": 2, "bonus": 0,  "damage_type": "瘀傷",
           "action": "$N右掌自胸前緩緩翻出﹐一招「貝葉初展」掌心舒開如葉﹐托向$n的$l" ]),
        ([ "name": "拂塵掃俗", "lvl": 0,  "attack": 7, "defense": 4, "force": 2, "bonus": 0,  "damage_type": "瘀傷",
           "action": "$N左袖輕輕一拂﹐「拂塵掃俗」右掌隨袖而至﹐斜斜拍向$n的$l" ]),
        ([ "name": "層林疊影", "lvl": 20, "attack": 6, "defense": 5, "force": 3, "bonus": 5,  "damage_type": "瘀傷",
           "action": "$N雙掌交替連翻﹐使出「層林疊影」掌影一重疊著一重﹐齊齊印向$n的$l" ]),
        ([ "name": "秋風落木", "lvl": 40, "attack": 6, "defense": 4, "force": 3, "bonus": 5,  "damage_type": "瘀傷",
           "action": "$N擰身斜跨一步﹐正是「秋風落木」單掌自上而下﹐劈向$n的$l" ]),
        ([ "name": "枝頭點露", "lvl": 60, "attack": 6, "defense": 4, "force": 3, "bonus": 5,  "damage_type": "內傷",
           "action": "$N駢指化掌一沉一挑﹐「枝頭點露」掌緣貼著肘底切向$n的$l" ]),
        ([ "name": "萬籟歸根", "lvl": 80, "attack": 6, "defense": 4, "force": 4, "bonus": 10, "damage_type": "內傷",
           "action": "$N雙掌一合一分沉聲吐氣﹐一式「萬籟歸根」掌力層層湧出﹐推向$n的$l" ]),
    });

    art_entry     = 20;
    art_entry_msg = HIY "你終於練成了千葉掌法。\n" NOR;

    ma_coef  = 10;
    mm_start = 30;
    mm_minus = 29;
    mm_coef  = 10;

    DAEMON_D->register_skill_daemon("buddha hands");
    setup();
}

int valid_enable(string usage)
{
    return usage == "unarmed" || usage == "parry";
}

int valid_learn(object me)
{
    if( userp(me) && !is_faction(me, "bonze.wele") )
        return notify_fail("你不是白象寺弟子﹐千葉掌法的路數你學不來。\n");
    return 1;
}

/* 空手招架的敘述（$n 是招架者，$N 是攻擊者）。 */
string parry_message(object me, object attacker, int full)
{
    if( mapp(me->query_temp("weapon")) && sizeof(me->query_temp("weapon")) ) return 0;
    return ({
        "$n手掌一翻﹐掌心貼著$N的來勢輕輕一引﹐將這一招帶偏了開去",
        "$n雙掌連拍﹐掌影如落葉紛飛﹐擋住了$N的攻勢",
        "$n左掌一托一卸﹐$N這一招便如打在層層樹影之中﹐全不著力",
    })[random(3)];
}

/* 葉底藏花（100 級，被動）：空手招架成功時，有 技能 ÷ 10 % 的機會順勢還一掌。 */
void counter(object me, object attacker)
{
    if( !objectp(me) || !objectp(attacker) || !living(me) ) return;
    if( environment(me) != environment(attacker) || !me->is_fighting(attacker) ) return;
    message_vision(HIY "$N手掌一翻﹐順著$n的來勢黏住一帶﹐另一掌已悄沒聲息地印了回去。\n" NOR, me, attacker, 1);
    special_hit(me, attacker, 0, pick_move(me), 100, 0, 0);
}

void parry_success(object me, object attacker, int full)
{
    int sk;

    if( !objectp(attacker) || !attacker->is_character() ) return;
    if( me->skill_mapped("unarmed") != art_id ) return;
    if( mapp(me->query_temp("weapon")) && sizeof(me->query_temp("weapon")) ) return;
    sk = me->query_skill(art_id, 1);
    if( sk < COUNTER_LEVEL ) return;
    if( random(1000) >= sk ) return;   // 技能 ÷ 10 %
    call_out("counter", 0, me, attacker);
}
