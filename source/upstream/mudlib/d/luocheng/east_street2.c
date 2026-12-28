// /d/luocheng/east_street2.c — 羅城：東大街。敘述：新寫。
// 區域文件見 docs/AREA_LUOCHENG.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "東大街");
    set("long", @LONG
這一段街面窄了些﹐兩旁多是住家﹐門楣上的春聯褪成了淡粉色﹐有幾戶門前掛著白燈籠﹐燈籠紙早破了﹐只剩竹骨。北邊一塊黑漆金字的藥鋪招牌倒是擦得乾乾淨淨﹐在這條死街上顯得格外扎眼。
LONG
    );
    set("exits", ([
        "west" : __DIR__"east_street1",
        "east" : __DIR__"east_gate",
        "north" : __DIR__"herb_shop",
    ]));
    set("objects", ([
        "/d/npc/ghost/hungry_ghost" : 1,
    ]));
    set("map/area", "羅城");
    setup();
    replace_program(ROOM);
}
