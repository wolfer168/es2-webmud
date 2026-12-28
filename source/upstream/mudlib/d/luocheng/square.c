// /d/luocheng/square.c — 羅城：廣場。敘述：舊站原文。
// 區域文件見 docs/AREA_LUOCHENG.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "廣場");
    set("long", @LONG
這裡是羅城中央的廣場﹐往西走就是李家村。奇怪的是在這城中你找不到一個人的身影﹐這裡陰風陣陣就只有些飛鳥和走禽。水井也好像很久沒人用過了﹐你只細一看﹐井中傳來陣陣血腥味。你只覺這城鎮說不出的詭異﹐還是快點離開吧。
LONG
    );
    set("exits", ([
        "west" : __DIR__"west_street",
        "east" : __DIR__"east_street1",
        "north" : __DIR__"north_street",
        "south" : __DIR__"south_street",
    ]));
    set("detail/水井", "井口長滿了青苔﹐井繩早已爛斷。湊近一聞﹐一股血腥味從井底幽幽冒上來﹐教人胃裡一陣翻騰。");
    set("objects", ([
        __DIR__"npc/crow" : 3,
        "/d/npc/ghost/plague_ghost" : 2,
    ]));
    set("map/area", "羅城");
    setup();
    replace_program(ROOM);
}
