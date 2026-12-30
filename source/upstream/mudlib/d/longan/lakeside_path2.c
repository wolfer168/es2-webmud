// /d/longan/lakeside_path2.c — 龍安：湖畔小路。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "湖畔小路");
    set("long", @LONG
小路在這裡貼近了湖岸，岸邊倒扣著幾條破舊的小漁船，船底朝天，木板曬得發白開裂。泥灘上散著些魚骨與螺殼，湖上飄來的腥氣裡帶著一股說不出的寒意，叫人不由得想離水遠一些。
LONG
    );
    set("exits", ([
        "northwest" : __DIR__"lakeside_path",
        "south" : __DIR__"lakeside_path3",
    ]));
    set("map/area", "龍安鎮");
    setup();
    replace_program(ROOM);
}
