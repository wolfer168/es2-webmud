// /d/longan/tower/f4_scorched_hall.c — 妖塔四層：焦痕廊。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

#include "tower.h"

void create()
{
    set("short", "焦痕廊");
    set("long", @LONG
石壁被煙燻得漆黑，伸手一摸，滿掌都是油膩的煙灰。地上一道焦痕從樓梯口一路延伸過來，兩旁的石板裂成一塊一塊，縫裡卡著燒剩的骨渣。空氣又乾又燙，吸進一口，喉嚨裡便泛起一股鐵鏽般的腥味。
LONG
    );
    set("exits", ([
        "north" : __DIR__"f4_banner_hall",
        "east" : __DIR__"f4_stairs",
    ]));
    set("objects", ([
        "/d/npc/ghost/hikesibaba" : 1,
    ]));
    set("map/area", "妖塔");
    set("map/layer", "四層");
    setup();
}
