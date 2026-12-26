/*---
description: 大日金剛杖法（vajra staff，NEW 新版武功寫法）。寶蓮寺的雙手杖法，也可 enable 在招架上。
             舊站只留下名稱與代碼（寶蓮寺弟子史賓的技能表），招式全部新寫：柔中帶剛、守多攻少。
             設計見 docs/martial_arts/寶蓮寺_門派設計.md（使用者定案，2026-12-26；招式待使用者確認）。
---*/
#include <ansi.h>
#include "/std/martial_art.h"

inherit "/std/martial_art";

#define GUARD_LEVEL     100     // 金剛護法：幾級起

private void create()
{
    seteuid(getuid());

    art_id    = "vajra staff";
    art_name  = "大日金剛杖法";
    art_usage = "twohanded staff";
    art_desc  = "寶蓮寺的護身杖法，杖頭畫圓封住來路，對方露出破綻才一杖點出；"
                + "守多攻少，也能用來招架。";
    art_bonus = 0;

    /* 比照區冥杖法，命中、傷害略低，防守略高；治療門派的杖法不必強。 */
    moves = ({
        ([ "name": "蓮開見性", "lvl": 0,  "attack": 6, "defense": 7, "force": 2, "bonus": 0,  "damage_type": "瘀傷",
           "action": "$N雙手握杖當胸一豎﹐杖頭緩緩畫了個圓﹐待$n招式用老﹐才一杖點向$n的$l" ]),
        ([ "name": "楊柳拂塵", "lvl": 0,  "attack": 7, "defense": 6, "force": 2, "bonus": 0,  "damage_type": "瘀傷",
           "action": "$N使出「楊柳拂塵」﹐杖身斜斜一擺﹐杖梢柔柔掃過﹐轉眼已到$n的$l" ]),
        ([ "name": "金剛杵地", "lvl": 20, "attack": 6, "defense": 6, "force": 3, "bonus": 5,  "damage_type": "瘀傷",
           "action": "$N沉腰坐馬﹐杖尾往地上一頓﹐借著反彈之勢使出「金剛杵地」﹐杖頭挑向$n的$l" ]),
        ([ "name": "明鏡無塵", "lvl": 40, "attack": 7, "defense": 6, "force": 3, "bonus": 5,  "damage_type": "瘀傷",
           "action": "$N左手滑到杖腰﹐右手一壓杖尾﹐正是「明鏡無塵」﹐杖頭自下翻起砸向$n的$l" ]),
        ([ "name": "普渡慈航", "lvl": 60, "attack": 7, "defense": 5, "force": 4, "bonus": 10, "damage_type": "瘀傷",
           "action": "$N一招「普渡慈航」﹐雙臂平平一送﹐禪杖如撐船一般直戳$n的$l" ]),
        ([ "name": "層蓮護法", "lvl": 80, "attack": 8, "defense": 7, "force": 3, "bonus": 10, "damage_type": "內傷",
           "action": "$N杖影層層疊疊封住周身﹐「層蓮護法」卻有一杖從縫隙裡點出﹐落向$n的$l" ]),
    });

    art_entry     = 20;
    art_entry_msg = HIY "你終於練成了大日金剛杖法。\n" NOR;

    ma_coef  = 10;
    mm_start = 30;
    mm_minus = 29;
    mm_coef  = 10;

    DAEMON_D->register_skill_daemon("vajra staff");
    setup();
}

int valid_enable(string usage)
{
    return usage == "twohanded staff" || usage == "parry";
}

int valid_learn(object me)
{
    if( !userp(me) ) return 1;
    if( !is_faction(me, "bonze.kind") )
        return notify_fail("你不是寶蓮寺弟子﹐大日金剛杖法的路數你學不來。\n");
    return 1;
}

string parry_message(object me, object attacker, int full)
{
    object w;
    string wn;

    w = me->query_temp("weapon/twohanded staff");
    if( !objectp(w) ) return 0;
    wn = w->name();
    return ({
        "$n將" + wn + "斜斜一引﹐杖頭畫個小圈﹐把$N這一招帶到一旁",
        "$n雙手一錯﹐" + wn + "豎在身前﹐$N的攻勢撞在杖身上滑了開去",
        "$n退後半步﹐" + wn + "貼著$N的來勢輕輕一撥﹐化去了大半力道",
    })[random(3)];
}

/* 金剛護法（100 級起，被動；使用者定案，2026-12-26）：手持大日金剛杖法的雙手杖招架成功時，
 * 有 慧根 % 的機會回復自己的氣 技能 ÷ 4，同時防禦力（護甲）與風火雷冰傷害防禦力各 + 技能 ÷ 10。
 * 每次觸發都再加上去（會疊加，使用者定案，2026-12-26），離開戰鬥後歸零。 */
#define GUARD_KEYS  ({ "armor", "armor_vs_fire", "armor_vs_ice", "armor_vs_lightning", "armor_vs_wind" })
#define GUARD_TEMP  "vajra_staff/guard"

void remove_guard(object me)
{
    int n;

    if( !objectp(me) ) return;
    n = me->query_temp(GUARD_TEMP);
    if( n <= 0 ) return;
    foreach( string key in GUARD_KEYS ) me->add_temp("apply/" + key, -n);
    me->delete_temp(GUARD_TEMP);
}

/* 每 2 秒看一次：離開戰鬥就把加成拿掉。 */
void check_guard(object me)
{
    if( !objectp(me) || !me->query_temp(GUARD_TEMP) ) return;
    if( !me->is_fighting() ) { remove_guard(me); return; }
    call_out("check_guard", 2, me);
}

void do_guard(object me, int sk)
{
    int n = sk / 10;

    if( !objectp(me) || !living(me) ) return;
    message_vision(HIY "$N杖勢一收﹐默誦一聲佛號﹐翻騰的氣血漸漸平復下來。\n" NOR, me);
    me->supplement_stat("kee", sk / 4);
    foreach( string key in GUARD_KEYS ) me->add_temp("apply/" + key, n);
    // 第一次觸發才開始看是否離開戰鬥；之後的觸發只累加。
    if( me->add_temp(GUARD_TEMP, n) == n ) call_out("check_guard", 2, me);
}

void parry_success(object me, object attacker, int full)
{
    int sk;

    if( !objectp(attacker) || !attacker->is_character() ) return;
    if( !objectp(me->query_temp("weapon/twohanded staff")) ) return;
    if( me->skill_mapped("twohanded staff") != art_id ) return;
    sk = me->query_skill(art_id, 1);
    if( sk < GUARD_LEVEL ) return;
    if( random(100) >= me->query_attr("wis") ) return;   // 慧根 %
    call_out("do_guard", 0, me, sk);
}
