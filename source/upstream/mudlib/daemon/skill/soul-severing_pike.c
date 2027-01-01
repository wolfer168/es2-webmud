/*---
description: 斷魂槍法（NEW 新版武功寫法）。龍安張府張歷的家傳槍法，可用在單手槍與雙手槍；
             特殊能力「斷魂」：對手傷得越重越容易觸發，一槍穿甲直入；
             「屠龍」：對野獸這類非人對手，每一槍傷害多一成。
             設計見 docs/martial_arts/龍安_三套武功.md。
---*/
#include <ansi.h>
#include "/std/martial_art.h"

inherit "/std/martial_art";

#define SKILL_ID     "soul-severing pike"
#define LEARN_BASE   40     // 學習條件：單手槍法＋雙手槍法合計 40 以上
#define SEVER_MAX    25     // 斷魂的基本機率，練滿時 25%，再乘上對手的傷勢
#define SEVER_LOW    30     // 對手的氣剩三成以下時，機率另外加
#define SEVER_BONUS  10
#define SEVER_PCT    130    // 斷魂這一槍的傷害 %
#define SLAY_PCT     110    // 屠龍：打野獸的傷害 %
#define SEVER_ROUND  "soul_severing/round"

mapping *pike_moves = ({
    ([ "name": "驚魂", "attack": 6, "defense": 1, "force": 1, "bonus": 10, "damage_type": "刺傷",
       "action": "$N槍桿一抖﹐槍尖顫出碗口大的槍花﹐「驚魂」罩住了$n的$l" ]),
    ([ "name": "追魄", "attack": 7, "defense": 1, "force": 1, "bonus": 10, "damage_type": "刺傷",
       "action": "$N踏步進身使出「追魄」﹐$w如毒蛇吐信﹐直扎$n的$l" ]),
    ([ "name": "撥雲", "attack": 6, "defense": 3, "force": 1, "bonus": 5, "damage_type": "刺傷",
       "action": "$N槍頭向外一撥盪開門戶﹐這招「撥雲」順勢刺向$n的$l" ]),
    ([ "name": "索命", "attack": 5, "defense": 2, "force": 2, "bonus": 15, "damage_type": "刺傷",
       "action": "$N拖槍斜走兩步﹐猛地回身就是「索命」一槍﹐直奔$n的$l" ]),
    ([ "name": "屠龍", "attack": 4, "defense": 0, "force": 3, "bonus": 25, "damage_type": "刺傷",
       "action": "$N沉喝一聲「屠龍」﹐雙手擰緊$w連人帶槍撲進﹐扎向$n的$l" ]),
    ([ "name": "斷魂", "attack": 7, "defense": 1, "force": 1, "bonus": 10, "damage_type": "刺傷",
       "action": "$N槍纓一甩遮住$n的眼﹐「斷魂」的槍尖已從纓下挑向$n的$l" ]),
});

private void create()
{
    seteuid(getuid());

    art_id    = SKILL_ID;
    art_name  = "斷魂槍法";
    art_usage = "pike";
    art_desc  = "龍安張府的家傳槍法，殺氣重、守勢薄；對手傷得越重，"
                + "越容易被一槍從甲葉縫裡扎個透心。";
    art_bonus = 0;
    art_name_color = HIR;
    moves = pike_moves;

    art_entry        = 20;
    art_entry_reward = 1;
    art_entry_msg    = "你終於練成了斷魂槍法。\n";

    ma_coef  = 10;
    mm_start = 41;
    mm_minus = 40;
    mm_coef  = 10;

    DAEMON_D->register_skill_daemon(SKILL_ID);
    setup();
}

int valid_enable(string usage)
{
    return usage == "pike" || usage == "twohanded pike";
}

int valid_learn(object me)
{
    if( me->query_skill("pike", 1) + me->query_skill("twohanded pike", 1) < LEARN_BASE )
        return notify_fail("你的槍法根基尚淺﹐還使不動這套槍法。\n");
    return 1;
}

/* 屠龍：野獸（龍、蛇、虎豹這類）。 */
int is_beast(object ob)
{
    return objectp(ob) && ob->query_race() == "beast";
}

/* 斷魂的機率：對手的氣剩得越少越高，剩三成以下另加。 */
int sever_chance(object me, object victim)
{
    int ratio, chance;

    ratio = kee_ratio(victim);
    if( ratio < 0 ) return 0;
    chance = scaled_chance(me, SEVER_MAX) * (100 - ratio) / 100;
    if( ratio <= SEVER_LOW ) chance += SEVER_BONUS;
    return chance;
}

void attack_using(object me, object opponent, object weapon)
{
    mapping m;
    int damage, pct;

    if( !opponent ) return;
    if( !objectp(weapon) ) weapon = 0;

    m = pick_move(me);
    pct = is_beast(opponent) ? SLAY_PCT : 100;
    damage = COMBAT_D->fight(me, opponent, SKILL_ID, make_action(m, pct), weapon);
    if( !objectp(me) || !living(me) || !objectp(opponent) || !living(opponent) ) return;
    if( environment(me) != environment(opponent) ) return;

    /* 斷魂：一回合最多一次。 */
    if( me->query_temp(SEVER_ROUND) == time() ) return;
    if( random(100) >= sever_chance(me, opponent) ) return;
    me->set_temp(SEVER_ROUND, time());
    message_vision(HIR "$N看準$n氣息已亂﹐槍尖一沉一挑﹐這一槍從甲葉縫裡直鑽了進去！\n" NOR,
        me, opponent);
    special_hit(me, opponent, weapon, pike_moves[5], SEVER_PCT * pct / 100, 100, HIT_MUST | HIT_NO_ARMOR);
}

void skill_advanced(object me, string skill)
{
    int lv;

    ::skill_advanced(me, skill);
    if( !userp(me) ) return;
    lv = me->query_skill(SKILL_ID, 1);

    /* 練成時膂力 +1，100 級機敏 +1；各只給一次。 */
    if( lv >= 20 && !me->query("martial_art/soul-severing pike/bonus_20") ) {
        me->set("martial_art/soul-severing pike/bonus_20", 1);
        me->set_attr("str", me->query_attr("str", 1) + 1);
        tell_object(me, HIY "你的膂力提高了。\n" NOR);
    }
    if( lv >= 100 && !me->query("martial_art/soul-severing pike/bonus_100") ) {
        me->set("martial_art/soul-severing pike/bonus_100", 1);
        me->set_attr("dex", me->query_attr("dex", 1) + 1);
        tell_object(me, HIY "你的機敏提高了。\n" NOR);
    }
}
