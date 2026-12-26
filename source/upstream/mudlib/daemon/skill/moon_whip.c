/*---
description: 太陰七損鞭（moon whip，NEW 新版武功寫法）。天月庵的單握鞭法。
             舊站只留下名稱與代碼（天月庵弟子 poly 的技能表），七招全部新寫：陰柔路子，先藏後發、纏勒點刺。
             100 級起有被動特效「損」：命中時有機會纏住對手，暫時降低對方的攻擊能力值。
             設計見 docs/martial_arts/天月庵_門派設計.md（使用者定案，2026-12-26）。
---*/
#include <ansi.h>
#include "/std/martial_art.h"

inherit "/std/martial_art";

#define SAP_LEVEL   100                 // 「損」從幾級起
#define SAP_TICKS   3                   // 維持幾個 tick
#define SAP_TEMP    "moon_whip/sapped"  // 記在對手身上：被減了多少攻擊能力值

private void create()
{
    seteuid(getuid());

    art_id    = "moon whip";
    art_name  = "太陰七損鞭";
    art_usage = "whip";
    art_desc  = "天月庵殘存的太陰門鞭法，陰柔綿密，先藏後發，"
                + "練到深處能纏住對手的手腕，教對方出招遲滯。";
    art_bonus = 0;

    /* 數值比照現有門派兵刃，攻守平均。 */
    moves = ({
        ([ "name": "月隱雲深", "lvl": 0,  "attack": 7, "defense": 6, "force": 2, "bonus": 0,  "damage_type": "瘀傷",
           "action": "$N使出「月隱雲深」﹐手腕輕抖﹐$w悄沒聲息地捲向$n的$l" ]),
        ([ "name": "寒潮暗湧", "lvl": 0,  "attack": 6, "defense": 7, "force": 2, "bonus": 0,  "damage_type": "瘀傷",
           "action": "$N左袖遮住來路﹐一記「寒潮暗湧」自袖底甩出﹐$w纏向$n的$l" ]),
        ([ "name": "缺月懸鉤", "lvl": 15, "attack": 7, "defense": 5, "force": 3, "bonus": 5,  "damage_type": "瘀傷",
           "action": "$N縱身而起﹐使出「缺月懸鉤」﹐$w在半空彎成鉤狀砸向$n的$l" ]),
        ([ "name": "霜落無聲", "lvl": 30, "attack": 8, "defense": 5, "force": 3, "bonus": 5,  "damage_type": "割傷",
           "action": "$N一招「霜落無聲」﹐$w貼地掠出﹐到了跟前才猛然掄向$n的$l" ]),
        ([ "name": "潮生月下", "lvl": 45, "attack": 7, "defense": 6, "force": 3, "bonus": 5,  "damage_type": "瘀傷",
           "action": "$N繞著$n踏出碎步﹐「潮生月下」連抖數圈﹐圈圈收緊勒向$n的$l" ]),
        ([ "name": "月蝕天心", "lvl": 60, "attack": 8, "defense": 5, "force": 4, "bonus": 10, "damage_type": "刺傷",
           "action": "$N右手$w一甩拉直﹐正是「月蝕天心」﹐鞭梢如槍尖般直點$n的$l" ]),
        ([ "name": "七損歸元", "lvl": 80, "attack": 8, "defense": 6, "force": 4, "bonus": 10, "damage_type": "內傷",
           "action": "$N沉聲一喝「七損歸元」﹐$w化作七道鞭影﹐一齊罩向$n的$l" ]),
    });

    art_entry     = 20;
    art_entry_msg = "你終於練成了太陰七損鞭。\n";

    ma_coef  = 10;
    mm_start = 30;
    mm_minus = 29;
    mm_coef  = 10;

    DAEMON_D->register_skill_daemon("moon whip");
    setup();
}

int valid_learn(object me)
{
    if( !userp(me) ) return 1;
    if( !is_faction(me, "bonze.moon") )
        return notify_fail("你不是天月庵弟子﹐太陰七損鞭的路數你學不來。\n");
    return 1;
}

/* 「損」（100 級起，被動；使用者定案，2026-12-26）：鞭法命中時，太陰七損鞭 ÷ 10 % 的機率纏住對手，
 * 對方攻擊能力值減 太陰七損鞭 ÷ 10，維持 3 tick，不疊加。 */
void restore_sap(object victim, int n)
{
    if( !objectp(victim) || victim->query_temp(SAP_TEMP) != n ) return;
    victim->add_temp("apply/attack", n);
    victim->delete_temp(SAP_TEMP);
}

void after_strike(object me, object opponent, object weapon, mapping m, int damage)
{
    int sk, n;

    if( damage <= 0 || !objectp(opponent) || !objectp(weapon) ) return;
    if( !living(opponent) || opponent->query_temp(SAP_TEMP) ) return;
    sk = me->query_skill(art_id, 1);
    if( sk < SAP_LEVEL ) return;
    if( random(100) >= sk / 10 ) return;

    n = sk / 10;
    opponent->add_temp("apply/attack", -n);
    opponent->set_temp(SAP_TEMP, n);
    call_out("restore_sap", SAP_TICKS * 2, opponent, n);
    message_vision(HIC "$N的" + weapon->name() + HIC "纏上$n的手腕一絞﹐$n手上一麻﹐出招頓時慢了下來。\n" NOR,
        me, opponent);
}
