// /d/luocheng/manor.c — 羅城：荒宅。敘述：新寫。
// 區域文件見 docs/AREA_LUOCHENG.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "荒宅");
    set("long", @LONG
這是一座兩進的宅子﹐看得出主人家境不差﹐廳上的紅木桌椅都還在﹐只是蒙著灰。院裡的井被一塊大石板壓住﹐石板上用硃砂畫著歪歪扭扭的符。廊下扔著一隻褪色的布娃娃﹐少了一隻眼睛﹐仰面朝天。
LONG
    );
    set("exits", ([
        "south" : __DIR__"empty_house",
    ]));
    set("detail/布娃娃", "布娃娃縫得很細﹐衣角繡著一個小小的「霜」字﹐少了的那隻眼睛像是給人硬扯掉的。");
    set("detail/井", "井口壓著一塊大石板﹐石板上用硃砂畫著符﹐筆畫歪斜﹐像是畫符的人手在發抖。");
    set("objects", ([
        "/d/npc/ghost/ghost_child" : 1,
    ]));
    set("map/area", "羅城");
    setup();
    replace_program(ROOM);
}
