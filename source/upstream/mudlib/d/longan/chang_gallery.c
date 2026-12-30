// /d/longan/chang_gallery.c — 龍安：張府側廊。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "張府側廊");
    set("long", @LONG
穿過一道不起眼的側門，便進了一條有頂的長廊，廊頂的木樑黑沉沉的，掛著幾盞沒點的燈籠。廊壁上每隔幾步嵌著一個鐵槍架，架上空空如也，只留下槍桿磨出的淺槽，看得出這條廊從前是給家丁值守用的。
LONG
    );
    set("exits", ([
        "east" : __DIR__"alley3",
        "west" : __DIR__"chang_gallery2",
    ]));
    set("map/area", "龍安鎮");
    setup();
    replace_program(ROOM);
}
