// /d/wuwei/yard_e.c — 武威軍營：校場東。房間敘述見 docs/AREA_WUWEI.md 第十節。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "校場東");
    set("long", @LONG
校場東側的空地上豎著十來具裹了草繩的木樁假人，樁身被刀槍戳砍得坑坑窪窪，有幾具顯然已換過好幾回。場邊的兵器架上插滿長槍，槍纓褪成了暗紅。黃土被踩得板結，每走一步都有硬邦邦的迴響。
LONG
    );
    set("exits", ([
        "east" : __DIR__"gate",
        "west" : __DIR__"yard",
        "north" : __DIR__"road_e",
    ]));
    set("objects", ([
        "/d/npc/stake" : 6,
    ]));
    set("map/area", "武威軍營");
    setup();
    replace_program(ROOM);
}
