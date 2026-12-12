/*---
description: 武陀灸術【五敗針法】（wuto-needle）。武陀灸堂方士的攻擊針法，enable 在
             針灸之術（cauterization）上，以 acupuncture 施針。五針各削減目標一項屬性，
             並依雙方該項屬性傷害目標；施針即進入戰鬥。
design: docs/martial_arts/武陀灸堂_門派設計.md 第五章（2026-10-27 定案）
---*/
#include <ansi.h>

inherit SKILL;

#define EXP_TIER 5   // 經驗倍數 1～5（使用者定案，2026-10-28）
#include "/daemon/skill/wuto_needle.h"

#define SKILL_ID "wuto-needle"
#define KILL_CMD "/cmds/std/kill"

void create()
{
    seteuid(getuid());
    DAEMON_D->register_skill_daemon(SKILL_ID);
    setup();
}

int valid_learn(object me) { return check_wuto(me); }

void skill_completed(object me, string skill)
{
    tell_object(me, HIY + gender_self(me) + "終於練成了五敗針法，五枚銀針在指間流轉，"
        "膽、骨、膂、甲、捷，針針都落在人身最軟的地方。\n" NOR);
}

/* W-01～W-05：屬性、傷害的精氣神、計算方式（avg 平均，sum 相加）。 */
mapping NEEDLES = ([
    "fear":   ([ "attr": "cor", "stats": ({ "gin", "kee", "sen" }), "calc": "avg",
                 "name": "敗膽一針", "color": HIR ]),
    "foul":   ([ "attr": "con", "stats": ({ "kee" }), "calc": "sum",
                 "name": "敗骨二針", "color": HIW ]),
    "fail":   ([ "attr": "str", "stats": ({ "kee" }), "calc": "sum",
                 "name": "敗膂三針", "color": HIM ]),
    "fling":  ([ "attr": "cps", "stats": ({ "gin", "sen" }), "calc": "avg",
                 "name": "敗甲四針", "color": HIY ]),
    "fumble": ([ "attr": "dex", "stats": ({ "gin", "sen" }), "calc": "avg",
                 "name": "敗捷五針", "color": HIG ]),
]);

// 下針敘述：$N 施針者、$n 目標、$T 招名（照使用者定的格式，2026-12-12）。
mapping STRIKE_MSG = ([
    "fear":   "$N使出五敗針法中的$T往$n的督脈「長強」穴刺去 ...",
    "foul":   "$N使出五敗針法中的$T往$n的督脈「命門」「腰陽關」二穴雙針齊下 ...",
    "fail":   "$N使出五敗針法中的$T往$n的手陽明經「曲池」「手三里」「合谷」三穴連刺三針 ...",
    "fling":  "$N使出五敗針法中的$T往$n任脈「承漿」「神厥」「關元」「會陰」四穴四針刺出 ...",
    "fumble": "$N使出五敗針法中的$T往$n的任脈「璇璣」「華蓋」「紫宮」「鳩尾」「中極」五穴連珠發出五針 ...",
]);

// 中招敘述。
mapping HIT_MSG = ([
    "fear":   "$n心頭一陣發虛，冷汗涔涔而下，雙腿竟不由自主地打起顫來。",
    "foul":   "$n腰間一酸，渾身骨節像被抽去了筋，身子晃了兩晃。",
    "fail":   "$n兩臂一麻，手上氣力如潮水般退去，連兵刃都快握不住了。",
    "fling":  "$n腦中嗡的一響，心神渙散，眼前景物一陣搖晃。",
    "fumble": "$n指尖發麻，手腳頓時遲鈍了下來，一舉一動都慢了半拍。",
]);

// 中招敘述（練武假人）：死物只寫外觀留下的痕跡，不寫活人反應
// （使用者定案，2026-11-19，見 docs/NPC_DUMMY.md）。
mapping DUMMY_HIT_MSG = ([
    "fear":   "$n心口多了一個細小的針孔，針尾兀自輕輕顫動。",
    "foul":   "銀針斜斜釘在$n背後，$n紋風不動。",
    "fail":   "針尖扎進$n臂彎，發出「篤」的一聲輕響。",
    "fling":  "針勢快而無聲，只在$n腦後留下一點細小的痕跡。",
    "fumble": "針尖點在$n腕底，迸出一點細屑，$n依舊一動也不動。",
]);

private string needle_key(string spl)
{
    switch(spl) {
    case "fear": case "fear_first": case "敗膽一針": return "fear";
    case "foul": case "foul_second": case "敗骨二針": return "foul";
    case "fail": case "fail_third": case "敗膂三針": return "fail";
    case "fling": case "fling_fourth": case "敗甲四針": case "敗韌四針": return "fling";
    case "fumble": case "fumble_fifth": case "敗捷五針": case "敗敏五針": return "fumble";
    }
    return 0;
}

/* W-11：比照 kill 的限制。 */
private int can_attack(object me, object target)
{
    // 玩家不能對巫師下針；NPC（例如武道通）與巫師交手時照常施針。
    if( userp(me) && wizardp(target) ) return notify_fail("不行!!\n");
    if( environment(me)->query("no_fight") && !target->query("unprotect_mark") )
        return notify_fail("這裡不准戰鬥。\n");
    if( target->query("no_fight") ) return notify_fail("不行。\n");
    return 1;
}

int do_wuto(object me, string key, object target)
{
    mapping n = NEEDLES[key];
    string attr = n["attr"];
    int sk, mine, his, damage, amount, raw;

    sk = me->query_skill(SKILL_ID, 1);
    if( me->query_stat("sen") < 5 )
        return notify_fail(gender_self(me) + "的心神不足，捏不穩手中的針。\n");
    if( !can_attack(me, target) ) return 0;

    me->consume_stat("sen", 5);

    // W-13：以削減之前的雙方屬性計算傷害。
    mine = me->query_attr(attr);
    his = target->query_attr(attr);
    damage = n["calc"] == "avg" ? (mine + his) / 2 : mine + his;
    if( damage < 1 ) damage = 1;

    // 兩句：下針 → 中招；只有招名上色（高亮色換回青色前先 NOR）。
    needle_line(me, target, replace_string(STRIKE_MSG[key],
        "$T", "【" + n["color"] + n["name"] + NOR CYN "】"));
    needle_blank(me);
    needle_line(me, target, target->query("training_dummy") ? DUMMY_HIT_MSG[key] : HIT_MSG[key]);

    // W-11（使用者定案，2026-11-06）：必中。已經在交手就維持原本的狀態。
    // 還沒交手時：對玩家等於下 kill；對 NPC 等於下 fight，NPC 則對施針者下殺手。
    if( !me->is_fighting(target) ) {
        if( userp(target) )
            KILL_CMD->do_kill(me, target);
        else {
            me->fight_ob(target);
            target->kill_ob(me);
        }
    }

    // W-10：扣目前的值。
    foreach(string stat in n["stats"])
        target->consume_stat(stat, damage, me);

    // W-09：暫時削減屬性 1+sk/33，持續 sk/5 tick；同一針不疊加，重新計時。
    // 不把屬性削到 1 以下（以原本的屬性計，不含裝備）。
    amount = 1 + sk / 33;
    raw = target->query_attr(attr, 1);
    if( amount > raw - 1 ) amount = raw - 1;
    if( amount > 0 )
        set_needle_effect(target, "wuto_weaken_" + attr, key,
            ([ attr: -amount ]), sk / 5);

    // W-07：目標停頓 2 回合的機率 sk/8%（使用者定案，2026-11-06）。
    // 練武假人是死物：不觸發停頓，也不顯示敘述（使用者定案，2026-11-19）。
    if( !target->query("training_dummy") && random(100) < sk / 8 ) {
        needle_line(me, target, "$n身子一僵，一時竟提不起勁來。");
        target->start_busy(2);
    }
    COMBAT_D->report_status(target);

    needle_gain(me, SKILL_ID);
    me->start_busy(1);
    return 1;
}

varargs int acupuncture_cauterization(object me, string spl, object target)
{
    string key;
    object *enemies;

    if( !knows_needle(me, SKILL_ID) )
        return notify_fail(gender_self(me) + "還沒學會五敗針法。\n");
    if( !(key = needle_key(spl)) )
        return notify_fail("五敗針法沒有這種針法。\n");

    // 沒有指定對象時扎向正在交手的敵人。
    if( !objectp(target) ) {
        enemies = me->query_enemy();
        if( sizeof(enemies) ) target = enemies[0];
    }
    if( !objectp(target) || target == me || !objectp(target = needle_target(me, target)) )
        return notify_fail("這裡沒有可以下針的對象。\n");
    return do_wuto(me, key, target);
}
