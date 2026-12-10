// /d/taiyi/main_hall.c — 太乙觀正殿（N72）。房間敘述：設計表原文（統一全形標點）；設計見 docs/AREA_TAIYI.md、docs/maps/新太乙.xlsx。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "太乙觀正殿");
    set("long", @LONG
大殿高闊，梁柱漆得朱紅，殿心三尊神像並肩端坐，正是道門最尊的三清天尊，個個寶相莊嚴，垂眉俯視。供桌上香煙繚繞，蒲團前跪滿了祈福的信眾，木魚與誦經聲交織成一片，久久不散。
LONG
    );
    set("exits", ([
        "north" : __DIR__"yard",
        "south" : __DIR__"courtyard",
    ]));
    set("map/area", "太乙觀");
    setup();
    replace_program(ROOM);
}
