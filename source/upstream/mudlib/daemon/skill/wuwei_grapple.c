/*---
description: 擒拿術（NEW 新版武功寫法）。武威軍營捕縛奸細、制伏敵人的徒手功夫，重在制住人；
             打中時有機會把對手反剪住、讓他停頓；練成後每升一級加精、氣、神上限。
             設計見 docs/martial_arts/武威_擒拿術.md。
---*/
#include <ansi.h>
#include "/std/martial_art.h"

inherit "/std/martial_art";

#define FACTION "soldier.wuwei"
#define MERIT_NEEDED 50000      // 戰場功勳 5 萬（副將）
#define MOVE(x) "『" x "』"

private void create()
{
    seteuid(getuid());

    art_id    = "wuwei_grapple";
    art_name  = "擒拿術";
    art_usage = "unarmed";
    art_desc  = "武威軍營捕縛奸細、制伏敵人的擒拿功夫。一拿一扣之間制人於無形，"
                + "傷害不重，重在把對手縛住；練到深處，精、氣、神也隨之充沛。";
    art_bonus = 0;

    moves = ({
        ([ "name": "分筋拿腕", "lvl": 0,  "attack": 7, "defense": 4, "force": 0, "bonus": -5, "damage_type": "瘀傷",
           "action": "$N左掌虛晃﹐右手五指如鉤﹐" MOVE("分筋拿腕") "一把扣向$n的$l" ]),
        ([ "name": "錯骨扣肘", "lvl": 0,  "attack": 6, "defense": 5, "force": 0, "bonus": -5, "damage_type": "瘀傷",
           "action": "$N側身切入一招" MOVE("錯骨扣肘") "﹐右肘架住$n的臂彎﹐順勢扳向$n的$l" ]),
        ([ "name": "鎖臂纏龍", "lvl": 5,  "attack": 7, "defense": 4, "force": 1, "bonus": 0,  "damage_type": "瘀傷",
           "action": "$N一個箭步貼近身前﹐" MOVE("鎖臂纏龍") "雙手如環套向$n的$l" ]),
        ([ "name": "貼身絆摔", "lvl": 10, "attack": 6, "defense": 5, "force": 1, "bonus": 0,  "damage_type": "瘀傷",
           "action": "$N腰身一矮﹐右腿自下而上勾絆﹐" MOVE("貼身絆摔") "直逼$n的$l" ]),
        ([ "name": "反剪雙臂", "lvl": 20, "attack": 7, "defense": 4, "force": 1, "bonus": 0,  "damage_type": "瘀傷",
           "action": "$N左手按肩右手拿肘﹐" MOVE("反剪雙臂") "擰著$n的$l往身後折去" ]),
        ([ "name": "斷脈切腕", "lvl": 30, "attack": 8, "defense": 3, "force": 2, "bonus": 5,  "damage_type": "割傷",
           "action": "$N掌緣一豎﹐" MOVE("斷脈切腕") "快如閃電地切向$n的$l" ]),
    });

    /* 練成 10 級（使用者定案，2026-11-30）。 */
    art_entry     = 10;
    art_entry_msg = "你終於練成了擒拿術。\n";

    ma_coef  = 10;
    mm_start = 41;
    mm_minus = 40;
    mm_coef  = 10;

    DAEMON_D->register_skill_daemon("wuwei_grapple");
    setup();
}

/* 學習條件：武威軍營的軍人（平民入伍者），戰場功勳 5 萬以上（副將）。 */
int valid_learn(object me)
{
    if( !is_faction(me, FACTION) )
        return notify_fail("你不是武威軍營的軍人﹐擒拿術的路數你學不來。\n");
    if( me->query("soldier/from_fighter") )
        return notify_fail("你不是從平民入伍的﹐擒拿術的路數你學不來。\n");
    if( me->query_score("military service") < MERIT_NEEDED )
        return notify_fail("你的戰功還不夠分量﹐擒拿術暫且不能傳給你。\n");
    return 1;
}

/* 縛：打中並造成傷害後，機率 20% × 擒拿術等級 ÷ 200，把對手反剪住，對手停頓 2 回合。 */
void after_strike(object me, object opponent, object weapon, mapping m, int damage)
{
    if( !objectp(opponent) || damage <= 0 ) return;
    if( random(100) >= scaled_chance(me, 20) ) return;
    message_vision(HIW "$N趁勢欺入﹐雙手一扭一鎖﹐像捆人一般將$n的手臂反剪到背後﹐$n一時動彈不得。\n" NOR,
        me, opponent, 1);
    opponent->start_busy(2);
}

/* 每級獎勵（超過學成等級才給，每級只給一次，grapple/growth_level 記錄已給到第幾級）：
 *   精上限 +2～3、氣上限 +2～3、神上限 +1
 *   100 級：根骨 +1、膂力 +1；140 級：根骨 +2、膂力 +2；180 級：根骨 +3、膂力 +3（各只給一次、不累加）。 */
private void level_reward(object me, int lv)
{
    int n;

    me->advance_stat("gin", 2 + random(2));
    me->advance_stat("kee", 2 + random(2));
    me->advance_stat("sen", 1);

    n = lv == 100 ? 1 : lv == 140 ? 2 : lv == 180 ? 3 : 0;
    if( n > 0 ) {
        me->set_attr("con", me->query_attr("con", 1) + n);
        me->set_attr("str", me->query_attr("str", 1) + n);
        tell_object(me, HIY "你的筋骨在一拿一扣之間磨得更加堅實﹐根骨與膂力都提高了！\n" NOR);
    }
}

void skill_advanced(object me, string skill)
{
    int lv, done;

    ::skill_advanced(me, skill);
    if( !userp(me) ) return;
    lv = me->query_skill("wuwei_grapple", 1);
    if( lv <= 10 ) return;
    /* 這套獎勵上線前就練過的等級不補發：第一次記錄時從學成等級的下一級開始。 */
    if( !(done = me->query("wuwei_grapple/growth_level")) ) done = 10;
    if( done >= lv ) return;
    me->set("wuwei_grapple/growth_level", lv);
    for(done++; done <= lv; done++) level_reward(me, done);
}
