/*---
description: 雨花劍法（NEW 新版武功寫法）。龍安無腸老人（老漢）從詩稿《煙雨詩錄》化出來的左手劍；
             命中高、傷害平。特殊能力「煙雨醉吟」：身上帶著醉意才會觸發，醉得越深，
             左手劍越常多遞一劍、吟一句詩、回一點神；喝到天旋地轉反而亂劍。
             設計見 docs/martial_arts/龍安_三套武功.md。
---*/
#include <ansi.h>
#include "/std/martial_art.h"

inherit "/std/martial_art";

#define SKILL_ID     "rain-flower sword"
#define DRUNK_PENALTY 3     // 天旋地轉時，每招命中減這麼多
#define SEN_BASE     5      // 醉吟回神：5 + 雨花劍法 / 10

mapping *sword_moves = ({
    ([ "name": "細雨", "attack": 8, "defense": 3, "force": 1, "bonus": 0, "damage_type": "割傷",
       "action": "$N左手$w輕輕一抖﹐「細雨」灑出點點寒星﹐點向$n的$l" ]),
    ([ "name": "落英", "attack": 7, "defense": 3, "force": 1, "bonus": 5, "damage_type": "割傷",
       "action": "$N衣袖一拂遮住劍勢﹐「落英」自袖底斜撩$n的$l" ]),
    ([ "name": "簷前滴", "attack": 8, "defense": 2, "force": 1, "bonus": 0, "damage_type": "刺傷",
       "action": "$N腳下不丁不八﹐左手$w一點一收﹐這招「簷前滴」連點$n的$l" ]),
    ([ "name": "穿林", "attack": 7, "defense": 3, "force": 1, "bonus": 5, "damage_type": "刺傷",
       "action": "$N側身穿步﹐使出「穿林」﹐左手$w貼著來勢刺入$n的$l" ]),
    ([ "name": "萍蹤", "attack": 6, "defense": 5, "force": 1, "bonus": 0, "damage_type": "割傷",
       "action": "$N足尖點地飄開半步﹐「萍蹤」未定﹐$w已反手抹向$n的$l" ]),
    ([ "name": "殘紅", "attack": 7, "defense": 2, "force": 1, "bonus": 10, "damage_type": "割傷",
       "action": "$N醉步踉蹌似要跌倒﹐左手$w卻自腋下翻出「殘紅」﹐削向$n的$l" ]),
});

/* 醉吟的詩句（自撰，出自《煙雨詩錄》）。 */
string *poems = ({
    "半壺濁酒半江雨", "簷前一滴落三更", "煙鎖寒江人未歸", "杏花落盡燕來遲", "一劍西風過小橋",
});

private void create()
{
    seteuid(getuid());

    art_id    = SKILL_ID;
    art_name  = "雨花劍法";
    art_usage = "secondhand sword";
    art_desc  = "一套從詩稿裡化出來的左手劍，劍勢輕細如雨、飄零如花；"
                + "醉意越濃，劍越快，詩也越多。";
    art_bonus = 0;
    art_name_color = HIC;
    moves = sword_moves;

    art_entry        = 25;
    art_entry_reward = 1;
    art_entry_msg    = "你練成了雨花劍法。\n";   // 舊站原文

    ma_coef  = 10;
    mm_start = 41;
    mm_minus = 40;
    mm_coef  = 10;

    DAEMON_D->register_skill_daemon(SKILL_ID);
    setup();
}

int valid_enable(string usage) { return usage == "secondhand sword"; }

/* 醉意分段，門檻與 daemon/condition/drunk.c 一致（同行雲舞天腳）：
 * 0 沒醉、1 有些醉意、2 七分醉意、3 天旋地轉。 */
int drunk_tier(object me)
{
    int d, cap;

    d = me->query_condition("drunk");
    if( !intp(d) || d <= 0 ) return 0;
    cap = me->query_attr("spi", 1) * me->query_stat_maximum("water") / 100;
    cap += me->query_skill("force");
    if( cap <= 0 ) return 0;
    if( d >= cap / 2 ) return 3;
    if( d >= cap / 4 ) return 2;
    if( d >= cap / 8 ) return 1;
    return 0;
}

/* 醉吟多遞一劍的機率（練滿時）：有些醉意 15%、七分醉意 30%、天旋地轉 30%。 */
int chant_max(int tier)
{
    switch( tier ) {
    case 1: return 15;
    case 2: return 30;
    case 3: return 30;
    }
    return 0;
}

void attack_using(object me, object opponent, object weapon)
{
    mapping m, act;
    int damage, tier;

    if( !opponent ) return;
    if( !objectp(weapon) ) weapon = 0;

    tier = drunk_tier(me);
    m = pick_move(me);
    act = make_action(m, 100);
    if( tier >= 3 ) act["attack"] -= DRUNK_PENALTY;     // 醉過頭，亂劍
    damage = COMBAT_D->fight(me, opponent, SKILL_ID, act, weapon);
    if( !tier || !objectp(me) || !living(me) || !objectp(opponent) || !living(opponent) ) return;
    if( environment(me) != environment(opponent) ) return;

    /* 煙雨醉吟：多遞一劍、吟一句詩、回一點神。 */
    if( random(100) >= scaled_chance(me, chant_max(tier)) ) return;
    message_vision(HIC "$N醉眼半睜﹐低吟一句「" + poems[random(sizeof(poems))] + "」﹐左手"
        + (weapon ? weapon->name() : "劍") + HIC "隨著詩句又點出一劍﹗\n" NOR, me);
    me->heal_stat("sen", SEN_BASE + me->query_skill(SKILL_ID, 1) / 10);
    special_hit(me, opponent, weapon, sword_moves[random(sizeof(sword_moves))], 100, 0);
}

void skill_advanced(object me, string skill)
{
    int lv;

    ::skill_advanced(me, skill);
    if( !userp(me) ) return;
    lv = me->query_skill(SKILL_ID, 1);

    /* 練成時機敏 +1，100 級悟性 +1；各只給一次。 */
    if( lv >= 25 && !me->query("martial_art/rain-flower sword/bonus_25") ) {
        me->set("martial_art/rain-flower sword/bonus_25", 1);
        me->set_attr("dex", me->query_attr("dex", 1) + 1);
        tell_object(me, HIY "你的機敏提高了。\n" NOR);
    }
    if( lv >= 100 && !me->query("martial_art/rain-flower sword/bonus_100") ) {
        me->set("martial_art/rain-flower sword/bonus_100", 1);
        me->set_attr("int", me->query_attr("int", 1) + 1);
        tell_object(me, HIY "你的悟性提高了。\n" NOR);
    }
}
