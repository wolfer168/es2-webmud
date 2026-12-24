/*---
description: 破陣兵技（NEW 新版武功寫法）。平陽寨的弟兄當年在軍中操練的兵器功夫，落草後照營規天天練；
             刀、槍、斧都能用（招名相同，敘述隨兵器變），可 enable 在單握、左握、雙握與招架。
             特殊能力「結陣」：同房有同樣會這套功夫的同伴在打同一個對手，每多一位命中多 5，最多算三位。
             目前只有 NPC 會，玩家無從學起。設計見 docs/martial_arts/平陽寨_破陣兵技.md。
---*/
#include <ansi.h>
#include "/std/martial_art.h"

inherit "/std/martial_art";

// 每招依兵器種類各一句敘述；傷害種類也隨兵器變。
private mapping texts;

private void create()
{
    seteuid(getuid());

    art_id    = "pozhen-arms";
    art_name  = "破陣兵技";
    art_usage = "blade";
    art_desc  = "平陽寨的弟兄當年在軍中操練出來的兵器功夫，落草之後仍舊照著營規天天練。"
                + "招式全取自行軍布陣，刀、槍、斧使來都是一個路數；"
                + "出手不求花俏，講的是進退有度、同袍相護，成群結隊時最是難纏。";
    art_bonus = 0;

    moves = ({
        ([ "name": "雁行斜進", "lvl": 0,  "attack": 6, "defense": 5, "force": 0, "bonus": 0 ]),
        ([ "name": "魚鱗疊浪", "lvl": 0,  "attack": 6, "defense": 6, "force": 0, "bonus": 0 ]),
        ([ "name": "偃月橫江", "lvl": 10, "attack": 7, "defense": 4, "force": 1, "bonus": 5 ]),
        ([ "name": "鶴翼雙分", "lvl": 20, "attack": 7, "defense": 5, "force": 1, "bonus": 5 ]),
        ([ "name": "陷陣先登", "lvl": 40, "attack": 9, "defense": 2, "force": 2, "bonus": 10 ]),
        ([ "name": "斬將搴旗", "lvl": 60, "attack": 9, "defense": 3, "force": 2, "bonus": 15 ]),
    });

    texts = ([
        "雁行斜進": ([
            "blade": "$N斜跨一步搶到側翼﹐使出「雁行斜進」﹐$w順勢斜劈$n的$l",
            "pike":  "$N斜跨一步搶到側翼﹐使出「雁行斜進」﹐$w順勢斜挑$n的$l",
            "axe":   "$N斜跨一步搶到側翼﹐使出「雁行斜進」﹐$w順勢斜砍$n的$l" ]),
        "魚鱗疊浪": ([
            "blade": "$N刀勢一層壓著一層﹐正是「魚鱗疊浪」﹐$w連環斫向$n的$l",
            "pike":  "$N槍影一層壓著一層﹐正是「魚鱗疊浪」﹐$w連環點向$n的$l",
            "axe":   "$N斧勢一層壓著一層﹐正是「魚鱗疊浪」﹐$w連環剁向$n的$l" ]),
        "偃月橫江": ([
            "blade": "$N擰腰將$w拖成半月﹐一招「偃月橫江」﹐刀鋒橫掃$n的$l",
            "pike":  "$N擰腰將$w掄成半月﹐一招「偃月橫江」﹐槍桿橫掃$n的$l",
            "axe":   "$N擰腰將$w掄成半月﹐一招「偃月橫江」﹐斧刃橫掃$n的$l" ]),
        "鶴翼雙分": ([
            "blade": "$N雙臂一分如鶴展翼﹐「鶴翼雙分」虛實兩路﹐$w自外向內截向$n的$l",
            "pike":  "$N雙臂一分如鶴展翼﹐「鶴翼雙分」虛實兩路﹐$w自外向內扎向$n的$l",
            "axe":   "$N雙臂一分如鶴展翼﹐「鶴翼雙分」虛實兩路﹐$w自外向內兜向$n的$l" ]),
        "陷陣先登": ([
            "blade": "$N大喝一聲搶步直入﹐「陷陣先登」不閃不避﹐$w當頭斬向$n的$l",
            "pike":  "$N大喝一聲搶步直入﹐「陷陣先登」不閃不避﹐挺$w直搠$n的$l",
            "axe":   "$N大喝一聲搶步直入﹐「陷陣先登」不閃不避﹐$w當頭劈落$n的$l" ]),
        "斬將搴旗": ([
            "blade": "$N欺近身前猛然沉腰﹐一招「斬將搴旗」﹐$w由下而上撩向$n的$l",
            "pike":  "$N欺近身前猛然沉腰﹐一招「斬將搴旗」﹐$w由下而上挑向$n的$l",
            "axe":   "$N欺近身前猛然沉腰﹐一招「斬將搴旗」﹐$w由下而上掄向$n的$l" ]),
    ]);
    // 招式表本身放刀的敘述（查看武功、圖鑑用）；出手時再依兵器換句。
    foreach(mapping m in moves) m["action"] = texts[m["name"]]["blade"];

    art_entry     = 10;
    art_entry_msg = "你終於練成了破陣兵技﹐出手收勢之間﹐隱隱已有千軍列陣的法度。\n";

    ma_coef  = 10;
    mm_start = 30;
    mm_minus = 29;
    mm_coef  = 10;

    DAEMON_D->register_skill_daemon("pozhen-arms");
    setup();
}

private string *USAGES = ({
    "blade", "secondhand blade", "twohanded blade",
    "pike", "secondhand pike", "twohanded pike",
    "axe", "secondhand axe", "twohanded axe",
});

/* 刀、槍、斧的單握、左握、雙握與招架都能用。 */
int valid_enable(string usage)
{
    return usage == "parry" || member_array(usage, USAGES) != -1;
}

/* 目前只有 NPC 會，玩家沒有人肯傳授。 */
int valid_learn(object me)
{
    return notify_fail("這是平陽寨營中的功夫，外人無從學起。\n");
}

/* 這把兵器是刀、槍還是斧（看拿在哪一個握法上）；不是這三類傳回 0。 */
private string kind_of(object me, object weapon)
{
    if( !objectp(weapon) ) return 0;
    foreach(string u in USAGES)
        if( me->query_temp("weapon/" + u) == weapon ) {
            string *w = explode(u, " ");
            return w[sizeof(w) - 1];
        }
    return 0;
}

/* 手上拿的刀、槍或斧（右手、左手、雙握）；沒有傳回 0。 */
private object weapon_in_hand(object me)
{
    object w;

    foreach(string u in USAGES)
        if( objectp(w = me->query_temp("weapon/" + u)) ) return w;
    return 0;
}

/* 結陣：同房還有幾位會破陣兵技的同伴正在打同一個對手（最多算三位）。 */
private int formation(object me, object opponent)
{
    int n;

    if( !objectp(environment(me)) ) return 0;
    foreach(object ob in all_inventory(environment(me))) {
        if( ob == me || !living(ob) || userp(ob) ) continue;
        if( !ob->query_skill("pozhen-arms", 1) || !ob->is_fighting(opponent) ) continue;
        if( ++n >= 3 ) break;
    }
    return n;
}

void attack_using(object me, object opponent, object weapon)
{
    mapping m, act;
    string kind;
    int damage;

    if( !opponent ) return;
    if( !objectp(weapon) ) weapon = 0;
    m = pick_move(me);
    kind = kind_of(me, weapon);
    if( !kind ) kind = "blade";
    m = m + ([ "action": texts[m["name"]][kind] ]);
    if( kind == "pike" ) m["damage_type"] = m["name"] == "偃月橫江" ? "瘀傷" : "刺傷";
    else if( kind == "axe" ) m["damage_type"] = "砍傷";
    act = make_action(m, 100);
    act["attack"] += formation(me, opponent) * 5;
    damage = COMBAT_D->fight(me, opponent, art_id, act, weapon);
    after_strike(me, opponent, weapon, m, damage);
}

/* 招架：軍中的守勢（$n 是招架者，$N 是攻擊者）。 */
string parry_message(object me, object attacker, int full)
{
    object w = weapon_in_hand(me);
    string wn = objectp(w) ? w->name() : "雙手";

    if( full )
        return ({
            "$n腳下釘樁也似紋絲不動﹐" + wn + "豎在身前一封一架﹐把$N的攻勢擋得點滴不漏",
            "$n沉肩坐馬﹐" + wn + "橫攔胸前﹐正是軍中「堅壁清野」的守法﹐$N的攻勢盡數落空",
        })[random(2)];
    return ({
        "$n不慌不忙退後半步﹐" + wn + "斜斜一格﹐卸開了$N的部分攻勢",
        "$n舉起" + wn + "硬接一記﹐雖然手臂一震﹐總算擋下了$N的一部分攻勢",
    })[random(2)];
}
