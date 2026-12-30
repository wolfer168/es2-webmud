// /d/longan/long_shrine.c — 龍安：龍家祠堂。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "龍家祠堂");
    set("long", @LONG
祠堂比大廳幽靜得多，正中供著龍家歷代先人的牌位，長明燈燃著豆大的火苗，香爐裡的香灰積得滿滿的。牌位旁掛著一根斑駁的老杖，杖頭的龍首缺了一隻角，據說是龍家先祖當年與人相拚時崩斷的。
LONG
    );
    set("exits", ([
        "north" : __DIR__"long_hall",
    ]));
    set("map/area", "龍安鎮");
    setup();
    replace_program(ROOM);
}
