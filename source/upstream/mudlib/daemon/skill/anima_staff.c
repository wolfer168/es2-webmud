/*---
description: 區冥杖法（anima staff，NEW 新版武功寫法）。白象寺的雙手杖法，也可 enable 在招架上。
             招式取人靈區冥每百年重生為人、與善惡之賭的傳說。
             設計見 docs/martial_arts/白象寺_門派設計.md 第五節（使用者定案，2026-12-24）。
---*/
#include <ansi.h>
#include "/std/martial_art.h"

inherit "/std/martial_art";

#define WELE_ART_KEY    "anima staff"
#define WELE_ART_NAME   "區冥杖法"
#include "/daemon/skill/wele_cap.h"

#define STILL_LEVEL     100     // 如如不動：幾級起

private void create()
{
    seteuid(getuid());

    art_id    = "anima staff";
    art_name  = "區冥杖法";
    art_usage = "twohanded staff";
    art_desc  = "白象寺的雙手杖法，招式取人靈區冥百年一醒、善惡兩念的傳說；"
                + "禪杖沉穩，守多於攻，也能用來招架。";
    art_bonus = 0;

    /* 比照青邪杖法，命中、傷害略低，防守略高。 */
    moves = ({
        ([ "name": "百年一醒", "lvl": 0,  "attack": 6, "defense": 6, "force": 2, "bonus": 0,  "damage_type": "瘀傷",
           "action": "$N雙手持杖斜跨一步﹐「百年一醒」杖尾倒轉﹐戳向$n的$l" ]),
        ([ "name": "慧光普照", "lvl": 0,  "attack": 7, "defense": 6, "force": 2, "bonus": 0,  "damage_type": "瘀傷",
           "action": "$N禪杖當胸一立﹐一招「慧光普照」杖頭畫個圓弧﹐點向$n的$l" ]),
        ([ "name": "浮生如夢", "lvl": 20, "attack": 7, "defense": 5, "force": 3, "bonus": 5,  "damage_type": "瘀傷",
           "action": "$N杖勢連綿不絕﹐使出「浮生如夢」杖影層層翻滾﹐掃向$n的$l" ]),
        ([ "name": "蓮座撐天", "lvl": 40, "attack": 6, "defense": 7, "force": 3, "bonus": 5,  "damage_type": "瘀傷",
           "action": "$N沉肩坐馬撐杖而起﹐正是「蓮座撐天」杖端自下而上﹐挑向$n的$l" ]),
        ([ "name": "善惡兩念", "lvl": 60, "attack": 7, "defense": 4, "force": 4, "bonus": 10, "damage_type": "瘀傷",
           "action": "$N掄起禪杖旋身半周﹐挾著呼呼風聲﹐一式「善惡兩念」砸向$n的$l" ]),
        ([ "name": "法界歸一", "lvl": 80, "attack": 8, "defense": 5, "force": 3, "bonus": 10, "damage_type": "內傷",
           "action": "$N右掌輕按杖頭左手一送﹐「法界歸一」杖身筆直撐向$n的$l" ]),
    });

    art_entry     = 20;
    art_entry_msg = HIY "你終於練成了區冥杖法。\n" NOR;

    ma_coef  = 10;
    mm_start = 30;
    mm_minus = 29;
    mm_coef  = 10;

    DAEMON_D->register_skill_daemon("anima staff");
    setup();
}

int valid_enable(string usage)
{
    return usage == "twohanded staff" || usage == "parry";
}

int valid_learn(object me)
{
    if( !userp(me) ) return 1;
    if( !is_faction(me, "bonze.wele") )
        return notify_fail("你不是白象寺弟子﹐區冥杖法的路數你學不來。\n");
    if( me->query_skill("luohan force", 1) < 30 )
        return notify_fail("你的羅漢降魔功根基尚淺﹐還掄不穩這根禪杖。\n");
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
        "$n將" + wn + "當胸一橫﹐穩穩架住了$N的攻勢",
        "$n" + wn + "一點一撥﹐不疾不徐地把$N這一招引向一旁",
        "$n雙手持" + wn + "原地一轉﹐杖影如輪﹐$N的攻勢全撞在杖上",
    })[random(3)];
}

/* 如如不動（100 級，被動）：手持區冥杖法的雙手杖招架成功時，有 技能 ÷ 8 % 的機會震得對手停頓 1 回合。 */
void do_still(object me, object attacker)
{
    if( !objectp(me) || !objectp(attacker) || !living(me) ) return;
    if( environment(me) != environment(attacker) || !me->is_fighting(attacker) ) return;
    if( attacker->is_busy() ) return;
    message_vision(HIY "$N禪杖一橫穩如磐石﹐$n這一招撞在杖上﹐只震得虎口發麻﹐半晌回不過勁來。\n" NOR, me, attacker, 1);
    attacker->start_busy(1);
}

void parry_success(object me, object attacker, int full)
{
    int sk;

    if( !objectp(attacker) || !attacker->is_character() ) return;
    if( !objectp(me->query_temp("weapon/twohanded staff")) ) return;
    if( me->skill_mapped("twohanded staff") != art_id ) return;
    sk = me->query_skill(art_id, 1);
    if( sk < STILL_LEVEL ) return;
    if( random(800) >= sk ) return;   // 技能 ÷ 8 %
    call_out("do_still", 0, me, attacker);
}
