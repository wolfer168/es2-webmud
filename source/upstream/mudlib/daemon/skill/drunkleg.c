/*---
description: 行雲舞天腳（NEW 新版武功寫法）。盜賊專屬的徒手腿法，巫首不能學；
             六招招名合成一首七言打油詩。技能 140 起踢中時有機會順手牽羊偷走 NPC 身上的東西；
             喝了酒醉意越深傷害越高（最高 +20%）、偷竊機率越高，醉了還有機會把對手撞得跌坐在地。
             青邪宮才丐百里七寒收到劉愾之的信後傳授。
             設計見 docs/martial_arts/共通_行雲舞天腳.md。
---*/
#include <ansi.h>
#include "/std/martial_art.h"

inherit "/std/martial_art";

#define STEAL_LEVEL 140   // 順手牽羊從這個技能等級起

private void create()
{
    seteuid(getuid());

    art_id    = "drunkleg";
    art_name  = "行雲舞天腳";
    art_usage = "unarmed";
    art_desc  = "一路醉漢似的腿法，腳下東倒西歪，卻像踩著雲頭一般虛浮難測。"
                + "出腿時一勾一挑，往往連對手腰間的東西都一併勾了過來。";
    art_bonus = 0;
    art_name_color = HIG;   // 招名綠色（使用者指示，2026-12-11）

    /* 招名合起來是一首打油詩：
     * 醉臥雲頭腳朝天，東倒西歪似神仙。左腳踢歪天公帽，右腳勾走月娘錢。
     * 雲裡翻身不沾地，醒來荷包滿腰間。 */
    moves = ({
        ([ "name": "醉臥雲頭腳朝天", "lvl": 0, "attack": 6, "defense": 4, "force": 1, "bonus": 0,
           "damage_type": "瘀傷",
           "action": "$N身子往後一仰像要醉倒在地﹐一記「醉臥雲頭腳朝天」﹐右腳卻倒蹬向$n的$l" ]),
        ([ "name": "東倒西歪似神仙", "lvl": 0, "attack": 5, "defense": 5, "force": 1, "bonus": 0,
           "damage_type": "瘀傷",
           "action": "$N腳步東一歪西一斜﹐正是「東倒西歪似神仙」﹐左腿貼著地面橫掃$n的$l" ]),
        ([ "name": "左腳踢歪天公帽", "lvl": 10, "attack": 6, "defense": 3, "force": 1, "bonus": 5,
           "damage_type": "瘀傷",
           "action": "$N一招「左腳踢歪天公帽」﹐左腳由下往上高高撩起﹐腳尖直踢$n的$l" ]),
        ([ "name": "右腳勾走月娘錢", "lvl": 30, "attack": 6, "defense": 4, "force": 1, "bonus": 0,
           "damage_type": "瘀傷",
           "action": "$N右腳在$n腰間輕輕一撥﹐順勢使出「右腳勾走月娘錢」﹐腳背反勾$n的$l" ]),
        ([ "name": "雲裡翻身不沾地", "lvl": 60, "attack": 5, "defense": 5, "force": 1, "bonus": 5,
           "damage_type": "瘀傷",
           "action": "$N凌空一個筋斗翻過$n頭頂﹐「雲裡翻身不沾地」﹐落下時雙腳踹向$n的$l" ]),
        ([ "name": "醒來荷包滿腰間", "lvl": 90, "attack": 5, "defense": 4, "force": 2, "bonus": 0,
           "damage_type": "瘀傷",
           "action": "$N打了個酒嗝搖搖晃晃地退開﹐這招「醒來荷包滿腰間」卻在退時一腳踩向$n的$l" ]),
    });

    /* 學成：累積到 5 級門檻時 gain，直接練成 5 級；學成那一級起每級給武術造詣 等級 × 10。 */
    art_entry        = 5;
    art_entry_reward = 1;
    art_entry_msg    = "你練成了行雲舞天腳﹐腳下虛虛浮浮﹐醉步之間竟似踩著一片行雲。\n";

    /* 每級武術造詣 等級 × 10；41 級起武學之道 (等級 - 40) × 10。 */
    ma_coef  = 10;
    mm_start = 41;
    mm_minus = 40;
    mm_coef  = 10;

    DAEMON_D->register_skill_daemon("drunkleg");
    setup();
}

/* 學習條件：盜賊專屬，巫首不能學。 */
int valid_learn(object me)
{
    if( me->query_class() != "thief" )
        return notify_fail("這路腳法走的是飛簷走壁的門道﹐你的根柢不對﹐練不來。\n");
    if( me->query_race() == "malik" )
        return notify_fail("巫首的筋骨天生與這路腳法相剋﹐練不來。\n");
    return 1;
}

/* 醉意分段，門檻與 daemon/condition/drunk.c 一致（玩家喝酒時看到的三段提示）：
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

/* 醉意的傷害加成（%）：有些醉意 +5、七分醉意 +10、天旋地轉 +20。 */
int drunk_damage_bonus(object me)
{
    switch( drunk_tier(me) ) {
    case 3: return 20;
    case 2: return 10;
    case 1: return 5;
    }
    return 0;
}

/* 出招：醉意越深傷害越高。 */
void attack_using(object me, object opponent, object weapon)
{
    mapping m;
    int damage;

    if( !opponent ) return;
    if( !objectp(weapon) ) weapon = 0;
    m = pick_move(me);
    damage = COMBAT_D->fight(me, opponent, art_id, make_action(m, 100 + drunk_damage_bonus(me)), weapon);
    after_strike(me, opponent, weapon, m, damage);
}

/* 偷到的東西怎麼稱呼：完整名稱、不加數量詞；錢用通俗說法（使用者指示，2026-12-11）。 */
string loot_name(object ob)
{
    if( ob->id("silver_money") ) return "銀兩";
    if( ob->id("coin_money") ) return "銅錢";
    return ob->name();
}

/* 順手牽羊：技能 140 起，玩家踢中 NPC 時判定；每個對手只偷一次。
 * 機率（千分比）：(技能 - 100) × 10 ÷ 20，140 級 2%、200 級 5%；醉意每段再 +1%。 */
void try_steal(object me, object victim)
{
    object *inv, ob;
    int lv, chance;

    if( !userp(me) || userp(victim) ) return;
    if( victim->query_temp("drunkleg_stolen") ) return;
    lv = me->query_skill(art_id, 1);
    if( lv < STEAL_LEVEL ) return;
    chance = (lv - 100) * 10 / 20 + drunk_tier(me) * 10;
    if( random(1000) >= chance ) return;

    inv = filter_array(all_inventory(victim), (: !$1->query("equipped")
        && !$1->query("no_steal") && !$1->query("rainner_snake") :));
    if( !sizeof(inv) ) return;
    ob = inv[random(sizeof(inv))];
    if( !ob->move(me) ) return;   // 太重拿不動就算了
    victim->set_temp("drunkleg_stolen", 1);
    tell_object(me, HIW "你醉步一錯﹐腳尖在" + victim->name() + HIW "腰間輕輕一勾﹐把"
        + loot_name(ob) + HIW "挑進了自己懷裡。\n" NOR);
}

/* 踢中之後：順手牽羊；身上有醉意時 10% 把對手撞得跌坐在地，停頓 2 tick。 */
void after_strike(object me, object opponent, object weapon, mapping m, int damage)
{
    if( !objectp(opponent) || damage <= 0 ) return;

    try_steal(me, opponent);

    if( !objectp(opponent) || environment(opponent) != environment(me) ) return;
    if( drunk_tier(me) < 1 || random(100) >= 10 ) return;
    message_vision(HIW "$N腳下一個踉蹌像要栽倒﹐身子卻從意想不到的角度斜撞過去﹐把$n撞得一屁股跌坐在地。\n" NOR,
        me, opponent);
    opponent->start_busy(2);
}
