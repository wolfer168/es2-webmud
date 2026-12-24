// /d/wele/tianwang.c — 白象寺：天王殿。敘述新寫（使用者確認，2026-12-24）。
// 區域文件見 docs/AREA_WELE.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "天王殿");
    set("long", @LONG
天王殿正中供著一尊袒腹含笑的彌勒佛，兩側分立四大天王，或抱琵琶、或握寶劍，個個怒目圓睜，與彌勒的笑臉一喜一威。殿內香煙繚繞，進香的善男信女來來往往，殿後的誦經聲隱隱傳來，一聲緊接著一聲。
LONG
    );
    set("exits", ([
        "north" : __DIR__"gate",
        "south" : __DIR__"yard",
    ]));
    set("objects", ([
        __DIR__"npc/reception_monk" : 1,
    ]));
    set("no_fight", 1);
    set("map/area", "白象寺");
    setup();
    replace_program(ROOM);
}
