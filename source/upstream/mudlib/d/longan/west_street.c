// /d/longan/west_street.c — 龍安：西大街。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "西大街");
    set("long", @LONG
從廣場往西，街面寬了起來，兩旁是幾家米舖、布莊與香燭店，舖面雖小，招牌卻擦得乾乾淨淨。街上行人不多，挑水的、趕驢的慢悠悠地走著，看來龍安的日子一向過得不緊不慢。
LONG
    );
    set("exits", ([
        "east" : __DIR__"square",
        "west" : __DIR__"west_street2",
    ]));
    set("map/area", "龍安鎮");
    setup();
    replace_program(ROOM);
}
