// /d/longan/lakeshore.c — 龍安：湖邊。敘述：舊站原文（es2tips〈龍安鎮,黑龍,九轉異龍珠〉）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "湖邊");
    set("long", @LONG
這裡就是寧波湖了，據說寧波湖裏睡著一條龍，有人說它十年一醒，醒後需要吞食十對童男童女。也有人說它百年一醒，醒後化為人型，在人世間度過七十七年後，便會來此沈睡。久爾久之，關於寧波湖的傳說也就傳開了，而寧波湖也成了來龍安的旅客必遊的景點。
LONG
    );
    set("exits", ([
        "east" : __DIR__"lakeside_path4",
    ]));
    set("map/area", "龍安鎮");
    setup();
    replace_program(ROOM);
}
