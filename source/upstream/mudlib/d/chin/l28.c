// /d/chin/l28.c — 畫室內堂（L28）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "畫室內堂");
    set("long", @LONG
這是一間燈火慘暗，充滿了顏料味道的小畫房，北邊的小木門是通往大畫廊。堂中的擺設簡單，一張小小的畫桌，南邊的壁爐燒著一鍋鍋的滾水，壁爐旁一張小工作檯上躺著幾枝剛黏合好的畫筆，西面的牆上稀稀落落地掛著幾幅畫，你似乎見到有塊空白處隱約寫著一些字。
LONG
    );
    set("exits", ([
        "east" : __DIR__"n28",
    ]));
    set("objects", ([
        "/d/chin/npc/yu_wen" : 1,
    ]));
    set("map/area", "青邪宮");
    setup();
    replace_program(ROOM);
}
