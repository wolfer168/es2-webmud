// /d/pingyang/s_road.c — 平陽山：s路。敘述：舊站原文（刪一個「的」避免標點凸出）。
// 區域文件見 docs/AREA_PINGYANG.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "s路");
    set("long", @LONG
一條崎嶇的小路緩緩通往北邊的平陽山。路兩邊的樹木漸漸變得稀疏起來﹐而路兩旁的野草卻越來越茂盛了。散落在野草中的各色野花就好像是夜空中的繁星﹐點綴著這裡的景色。
LONG
    );
    set("exits", ([
        "east" : __DIR__"forest_edge",
        "south" : __DIR__"shop",
        "northup" : __DIR__"mountain_path",
    ]));
    set("map/area", "平陽山");
    setup();
    replace_program(ROOM);
}
