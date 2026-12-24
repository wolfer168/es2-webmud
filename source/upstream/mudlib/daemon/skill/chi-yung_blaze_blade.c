/*---
description: 杞庸火焰刀（chi-yung blaze blade，NEW 新版武功寫法）。白象寺的雙手刀法，刀上火勢由星火到燎原。
             設計見 docs/martial_arts/白象寺_門派設計.md 第五節（使用者定案，2026-12-24）。
---*/
#include <ansi.h>
#include "/std/martial_art.h"

inherit "/std/martial_art";

#define WELE_ART_KEY    "chi-yung blaze blade"
#define WELE_ART_NAME   "杞庸火焰刀"
#include "/daemon/skill/wele_cap.h"

#define KARMA_LEVEL     100     // 業火纏刀：幾級起
#define KARMA_CHANCE    15      // 業火纏刀：每刀的機率（%）

private void create()
{
    seteuid(getuid());

    art_id    = "chi-yung blaze blade";
    art_name  = "杞庸火焰刀";
    art_usage = "twohanded blade";
    art_desc  = "白象寺的雙手刀法，相傳出自杞庸。刀勢由星火初燃到劫火燎原，"
                + "越往後刀上的火勢越盛，後三招刀火並至。";
    art_bonus = 0;

    /* 比照瘋虎刀法略低：力道 6～10、加成 8～15（使用者同意，2026-12-24）。
     * 後三招帶火（element: fire）：同一擊 120%，其中 80% 刀傷、40% 火傷（見 attack_using）。 */
    moves = ({
        ([ "name": "星火初燃", "lvl": 0,  "attack": 8, "defense": -2, "force": 6,  "bonus": 8,  "damage_type": "割傷",
           "action": "$N雙手握刀平舉胸前﹐一招「星火初燃」刀身貼地疾掠﹐掃向$n的$l" ]),
        ([ "name": "火舌吞吐", "lvl": 0,  "attack": 9, "defense": -3, "force": 7,  "bonus": 10, "damage_type": "割傷",
           "action": "$N刀尖忽伸忽縮如火舌吞吐﹐驀地雙臂一振﹐「火舌吞吐」一刀直劈$n的$l" ]),
        ([ "name": "回風引焰", "lvl": 20, "attack": 10, "defense": -2, "force": 7, "bonus": 10, "damage_type": "割傷",
           "action": "$N轉身似欲離去﹐刀鋒卻反手翻起﹐正是「回風引焰」撩向$n的$l" ]),
        ([ "name": "赤焰騰空", "lvl": 40, "attack": 9, "defense": -4, "force": 8,  "bonus": 12, "damage_type": "割傷",
           "element": "fire",
           "action": "$N刀勢一沉一旋﹐刀光隱隱泛起赤芒﹐「赤焰騰空」斜斬$n的$l" ]),
        ([ "name": "烈火焚城", "lvl": 60, "attack": 8, "defense": -5, "force": 9,  "bonus": 14, "damage_type": "割傷",
           "element": "fire",
           "action": "$N沉聲低喝刀隨聲落﹐一式「烈火焚城」帶起一溜火光﹐橫截$n的$l" ]),
        ([ "name": "劫火燎原", "lvl": 80, "attack": 8, "defense": -6, "force": 10, "bonus": 15, "damage_type": "割傷",
           "element": "fire",
           "action": "$N雙臂高擎長刀﹐刀身赤焰騰騰﹐使出「劫火燎原」當頭斫向$n的$l" ]),
    });

    art_entry     = 20;
    art_entry_msg = HIY "你終於練成了杞庸火焰刀。\n" NOR;

    ma_coef  = 10;
    mm_start = 30;
    mm_minus = 29;
    mm_coef  = 10;

    DAEMON_D->register_skill_daemon("chi-yung blaze blade");
    setup();
}

int valid_enable(string usage)
{
    return usage == "twohanded blade";
}

int valid_learn(object me)
{
    if( !userp(me) ) return 1;
    if( !is_faction(me, "bonze.wele") )
        return notify_fail("你不是白象寺弟子﹐杞庸火焰刀的路數你學不來。\n");
    if( me->query_skill("luohan force", 1) < 30 )
        return notify_fail("你的羅漢降魔功根基尚淺﹐催不動刀上的火勢。\n");
    return 1;
}

/* 火傷：照對手的火焰防禦力折減（和戰鬥系統的元素傷害同一算法）。 */
private int fire_damage(object me, object victim, int amount)
{
    int resist;

    if( amount < 1 || !objectp(victim) ) return 0;
    resist = victim->query_temp("apply/armor_vs_fire");
    if( resist < 0 ) resist = 0;
    amount = amount * 100 / (100 + resist);
    if( amount < 1 ) return 0;
    return victim->receive_damage(amount, me, me);
}

/* 帶火的三招：刀傷打八成，命中時再補這一擊一半（也就是原本的四成）的火傷。
 * 裝備有火焰傷害力時，戰鬥系統照現成規則另外再加。 */
void attack_using(object me, object opponent, object weapon)
{
    mapping m;
    int damage;

    if( !opponent ) return;
    if( !objectp(weapon) ) weapon = 0;
    m = pick_move(me);
    if( m["element"] != "fire" ) {
        damage = COMBAT_D->fight(me, opponent, art_id, make_action(m, 100), weapon);
    } else {
        damage = COMBAT_D->fight(me, opponent, art_id, make_action(m, 80), weapon);
        if( damage > 0 && objectp(opponent) ) fire_damage(me, opponent, damage / 2);
    }
    after_strike(me, opponent, weapon, m, damage);
}

/* 業火纏刀（100 級，被動）：命中後 15% 機會附加 技能 ÷ 2 的火焰傷害。 */
void after_strike(object me, object opponent, object weapon, mapping m, int damage)
{
    int sk;

    if( damage <= 0 || !objectp(opponent) || !objectp(me) ) return;
    sk = me->query_skill(art_id, 1);
    if( sk < KARMA_LEVEL || random(100) >= KARMA_CHANCE ) return;
    message_vision(HIR "刀鋒過處赤焰翻捲﹐$n身上登時騰起一團火光。\n" NOR, me, opponent, 1);
    fire_damage(me, opponent, sk / 2);
    if( objectp(opponent) ) show_status(opponent, kee_ratio(opponent));
}
