// /d/luocheng/npc/obj/yonghe_head.c — 雍和首：羅城雍和死後必掉（d/luocheng/npc/yonghe.c）。
// 不能穿戴；交給水月村余天山，連同九轉異龍珠換獸骨盔（雍和任務，2026-12-30）。

#include <ansi.h>

inherit ITEM;

void create()
{
    set_name(HIR "雍和首" NOR, ({ "brutal beast's head", "head" }));
    set_weight(3000);
    if( clonep() )
        set_default_object(__FILE__);
    else {
        set("unit", "顆");
        set("long", "雍和血淋淋的首級﹐一雙細眼還圓睜著﹐紅喙半張﹐看了教人心裡發毛。\n");
        set("value", 0);
        set("yonghe_head", 1);
    }
}
