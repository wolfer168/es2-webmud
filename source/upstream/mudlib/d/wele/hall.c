// /d/wele/hall.c — 白象寺：大雄寶殿。敘述新寫（使用者確認，2026-12-24）。
// 區域文件見 docs/AREA_WELE.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "大雄寶殿");
    set("long", @LONG
大雄寶殿是寺中最高大的殿宇，殿前一座三足銅鼎香煙裊裊。殿內正中端坐一尊金身釋迦牟尼佛，寶相莊嚴，迦葉、阿難侍立兩旁，佛前數十個蒲團排得整整齊齊。梵唱在高大的樑柱間迴盪不絕，聽得人心頭一片寧定。
LONG
    );
    set("exits", ([
        "north" : __DIR__"yard",
        "south" : __DIR__"backyard",
        "west" : __DIR__"luohan",
    ]));
    set("objects", ([
        __DIR__"npc/chanting_monk" : 2,
    ]));
    set("no_fight", 1);
    set("map/area", "白象寺");
    setup();
    replace_program(ROOM);
}
