// /d/longan/road.c — 龍安：東行官道。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "東行官道");
    set("long", @LONG
從官道岔口往東分出一條較窄的官道，路面的黃土被馬蹄踏得結結實實，兩旁是一畦畦田地，田埂上長滿了野草。路邊一塊木牌歪歪地指著東南，上頭刻著「龍安」二字，牌腳壓著幾塊大石，免得被人拔走。
LONG
    );
    set("exits", ([
        "southeast" : __DIR__"road2",
        "west" : "/d/wuwei/road8",
    ]));
    set("map/area", "龍安官道");
    setup();
    replace_program(ROOM);
}
