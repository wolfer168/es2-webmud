/* 收魂傘（灰）— 隨緣老道用少陰符四十九張、正陽符八十一張糊成的傘，還不能收鬼；
 * 要連同迷羅香交給空空和尚祈福，才換成能收鬼的黃色收魂傘（soul_umbrella.c）。
 * 任務流程見 d/luocheng/npc/soul_umbrella.h、docs/AREA_LUOCHENG.md。
 * 下線後留在身上（autoload）。 */
#include <ansi.h>

inherit ITEM;

void create()
{
    set_name(HIK "收魂傘" NOR, ({ "soul umbrella", "umbrella" }));
    set_weight(1200);
    if( clonep() )
        set_default_object(__FILE__);
    else {
        set("unit", "把");
        set("value", 0);
        set("long", "一把用竹骨撐起的油紙傘﹐傘面糊了一層又一層的黃符﹐黑字的是少陰﹐紅字的是正陽﹐歪歪斜斜的﹐看得出糊傘的人手不太穩。傘面灰撲撲的﹐還沒有半點靈氣。\n");
        set("no_sell", 1);
        set("luocheng_umbrella", "grey");
    }
}

string query_autoload() { return "1"; }
void autoload(string param) { }
