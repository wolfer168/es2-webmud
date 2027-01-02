// /d/longan/npc/black_dragon.c — 龍安 怪物：黑龍（舊站，湖底洞底）。
// 舊站：天下只有一條，死後靈魂借魔力復活，但復活後體內不再有九轉異龍珠；有幾種獨特法術（es2tips〈龍安鎮,黑龍,九轉異龍珠〉）。
// 做法：世上還有九轉異龍珠（有人拿著、還沒用掉）時，打死黑龍也不會再吐出來；龍珠用掉了才會再有。
// 加強（使用者同意，2026-12-30）：野獸技能 150、臂力 50、法術機率 30%；每條黑龍瀕死時會回氣兩次（共用恢復機制），敘述改得玄幻。
// 區域文件見 docs/AREA_LONGAN.md。

#include <npc.h>
#include <ansi.h>

#define PEARL       "/d/npc/obj/dragon_pearl"
#define DRAGON_GIN  1500
#define DRAGON_KEE  3000
#define DRAGON_SEN  800

void dragon_spell();

void create()
{
    seteuid(getuid());
    set_name("黑龍", ({ "black dragon", "dragon" }));
    set_race("beast");
    set_class("commoner");
    set_level(1);
    set("unit", "條");
    set("long", "一條通體漆黑的巨龍盤踞在洞底，身子比水桶還粗，鱗片一片片像生鐵鑄的，鱗縫裡隱隱流動著暗紅的光。牠每吐一口氣，四周的湖水便跟著翻湧一回，喉頭深處有一點幽光忽明忽滅，像是吞了一顆不肯熄滅的星子。\n");
    set("beast_actions", ({
        ([ "action": "$N龍首一昂﹐雙目中兩點赤光暴漲﹐張開巨口朝$n的$l咬落", "damage_type": "咬傷" ]),
        ([ "action": "$N巨尾在洞壁上一拍﹐碎石挾著湖水倒捲而起﹐尾梢橫掃$n的$l", "damage_type": "瘀傷" ]),
        ([ "action": "$N前爪探出﹐五根龍爪帶起五道黑氣﹐當頭抓向$n的$l", "damage_type": "抓傷" ]),
        ([ "action": "$N身子一盤一絞﹐龍鱗颳得石壁火星四濺﹐整條龍身朝$n的$l壓了下來", "damage_type": "瘀傷" ]),
        ([ "action": "$N龍鬚一抖﹐兩道墨綠的光從鬚梢激射而出﹐直透$n的$l", "damage_type": "刺傷" ]),
    }));
    set("attitude", "aggressive");
    set("chat_chance_combat", 30);
    set("chat_msg_combat", ({
        (: dragon_spell :),
    }));
    set_beast(10);
    set_attr("con", 80);    // 形體上限照根骨算，要在 setup() 之前設
    set_attr("str", 50);
    set("hunt_msg", "$N龍吟震耳﹐鱗甲翻湧間挾著腥風朝$n直撲過來！");   // 記仇敘述（combatd.c hunt_msg，使用者確認，2027-01-02）
    setup();
    foreach( string st, int v in ([ "gin": DRAGON_GIN, "kee": DRAGON_KEE, "sen": DRAGON_SEN ]) ) {
        set_stat_maximum(st, v);
        set_stat_effective(st, v);
        set_stat_current(st, v);
    }
    set_skill("beast", 150);    // set_beast(10) 在 setup() 裡設成 60，這裡再拉高
    // 回氣兩次（使用者指示，2026-12-30）：用 NPC 共用的恢復機制（std/char/npc.c）。
    // 精氣神或形體掉到一成以下就全部補滿、傷害力 +20，趕在昏倒與死亡之前。
    set_recovery(2);
    set("recovery_msg", HIY "\n$N喉頭那點幽光驟然大亮﹐整片湖底的水都朝牠捲了過去﹐身上的傷口在光裡一道道合攏！\n\n" NOR);
}

// 黑龍的法術：噴墨霧（傷神）或吐黑水（傷氣），打在場上所有的對手身上。
void dragon_spell()
{
    object me = this_object(), ob;
    object *enemy;

    if( !objectp(me) || !me->is_fighting() ) return;
    enemy = me->query_enemy() - ({ 0 });
    if( random(2) ) {
        message_vision(HIB "$N喉頭的幽光一黯﹐整個洞底忽然暗了下來﹐一團墨霧從龍口裡湧出﹐霧中千百張人臉張口哭號！\n" NOR, me);
        foreach( ob in enemy )
            if( environment(ob) == environment(me) ) {
                tell_object(ob, "那些哭聲一下子鑽進你的耳朵裡﹐你眼前一黑﹐心神像被人往下拖。\n");
                ob->consume_stat("sen", 30 + random(40), me);
            }
    } else {
        message_vision(HIC "$N仰天一吸﹐頭頂的湖水竟倒灌進牠口中﹐隨即化作一道漆黑的水龍﹐咆哮著橫掃整個洞底！\n" NOR, me);
        foreach( ob in enemy )
            if( environment(ob) == environment(me) ) {
                tell_object(ob, "黑水撞在你身上﹐又冰又辣﹐像有無數細鱗刮過皮肉。\n");
                ob->consume_stat("kee", 60 + random(90), me);
            }
    }
}

// 世上還有九轉異龍珠，就不再吐出來（舊站：復活後的黑龍體內不再有龍珠）。
int pearl_in_world()
{
    object *all = children(PEARL);

    foreach( object ob in all )
        if( clonep(ob) && environment(ob) ) return 1;
    return 0;
}

void die()
{
    object env = environment(), pearl;

    if( env && !pearl_in_world() ) {
        pearl = new(PEARL);
        message_vision(HIW "$N最後一聲長嘯震得湖水翻騰﹐龐大的身軀轟然倒下﹐喉頭一顆流光溢彩的珠子滾了出來。\n" NOR, this_object());
        pearl->move(env);
    } else if( env ) {
        message_vision(HIW "$N最後一聲長嘯震得湖水翻騰﹐龐大的身軀轟然倒下﹐喉頭那點幽光卻早已熄了。\n" NOR, this_object());
    }
    ::die();
}
