/* 思歸符（Hearth scroll）— 羅城收魂傘任務的獎品（交出 26～49 隻時給三張；d/luocheng/npc/soul_umbrella.h）。
 * 舊站有這張符，用法沒留下紀錄；照使用者定案（2026-12-28）做成：帶在身上就能 recall，
 * 回到存檔點（玩家 save 時記下的 startroom，沒有就回預設的出生地），用一次燒掉一張。
 * 可以疊在一起（「八張思歸符」是舊站的寫法）。 */
#include <ansi.h>
#include <login.h>

inherit COMBINED_ITEM;

void create()
{
    set_name("思歸符", ({ "hearth scroll", "scroll" }));
    if( !clonep() ) {
        set("long", "一張黃紙硃砂畫成的符﹐符腳寫著「思歸」兩個小字﹐筆畫歪歪扭扭﹐一看就知道是隨緣老道的手筆。帶在身上﹐想家的時候念頭一動 (recall)﹐符紙燒盡﹐人就回到了落腳的地方。\n");
        set("unit", "疊");
        set("base_unit", "張");
        set("base_value", 500);
        set("base_weight", 1);
    }
    set_amount(1);
    setup();
}

void init()
{
    if( environment() == this_player() )
        add_action("do_recall", "recall");
}

int do_recall(string arg)
{
    object me = this_player();
    string dest;

    if( environment() != me ) return 0;
    if( me->is_fighting() ) return notify_fail("你正在打鬥﹐靜不下心來催動思歸符。\n");
    if( me->is_busy() ) return notify_fail("你正忙著﹐騰不出手來。\n");
    if( environment(me)->query("no_recall") )
        return notify_fail("這裡的氣息古怪﹐思歸符怎麼也燒不起來。\n");
    dest = me->query("startroom");
    if( !stringp(dest) || dest == "" ) dest = START_ROOM;
    message_vision(HIY "$N捏著一張思歸符默念了幾句﹐符紙無火自燃﹐一團黃光把$N裹了起來﹐轉眼就不見了。\n" NOR, me);
    if( !me->move(dest) && !me->move(START_ROOM) ) {
        tell_object(me, "思歸符燒成了灰﹐你卻還站在原地。\n");
        add_amount(-1);
        return 1;
    }
    message("vision", HIY "一團黃光閃過﹐" + me->name() + "從光裡走了出來。\n" NOR, environment(me), me);
    add_amount(-1);
    return 1;
}
