// /d/pingyang/npc/deer.c — 平陽山麓的野獸：野鹿（舊站名單）。野獸強度 2，不主動攻擊。
// 區域文件見 docs/AREA_PINGYANG.md。

#include <npc.h>

void create()
{
    seteuid(getuid());
    set_name("野鹿", ({ "deer" }));
    set_race("beast");
    set_class("commoner");
    set_level(1);
    set("long", "一頭毛色灰褐的野鹿，在林子裡低頭啃著嫩葉，一聽見人聲，耳朵便豎了起來。\n");
    set("unit", "頭");
    set("beast_actions", ({
        ([ "action": "$N低頭用角往$n的$l頂去", "damage_type": "刺傷" ]),
        ([ "action": "$N後蹄一揚，往$n的$l踢去", "damage_type": "瘀傷" ])
    }));
    set_beast(2);
    setup();
}
