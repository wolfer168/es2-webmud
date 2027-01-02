// /d/rongfu/inner_gate.c — 榮府：內院門口。敘述：新寫。
// 設計：專案設計頁 rongfu/design/index.html（使用者確認，2027-01-02）；區域文件 docs/AREA_RONGFU.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "內院門口");
    set("long", @LONG
一道月洞門隔開了內外兩院，門旁蹲著一尊半人高的石佛像，佛面慈和，身上卻佈滿深淺不一的拳印掌痕，顯然常有人對著它練拳。門內花木扶疏，飄來一陣淡淡的花香，與前頭的肅穆大不相同。
LONG
    );
    set("exits", ([
        "south" : "/d/rongfu/hall",
        "north" : "/d/rongfu/inner_yard",
    ]));
    set("objects", ([
        "/d/rongfu/npc/stone_buddha" : 1,
    ]));
    set("map/area", "榮府");
    setup();
    replace_program(ROOM);
}
