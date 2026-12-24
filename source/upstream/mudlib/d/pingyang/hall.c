// /d/pingyang/hall.c — 平陽山：聚義廳。敘述：新寫。
// 區域文件見 docs/AREA_PINGYANG.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "聚義廳");
    set("long", @LONG
大廳寬敞高闊，正中懸著一塊「聚義」匾額，匾下一張虎皮交椅，兩旁長桌一字排開。廳裡收拾得乾乾淨淨，牆上掛滿了刀槍，卻沒有一件是擺著好看的。後牆開了一扇小門，門外隱約傳來呼呼的風聲。
LONG
    );
    set("exits", ([
        "south" : __DIR__"upper_camp",
        "east" : __DIR__"war_room",
        "north" : __DIR__"cliff_foot",
    ]));
    set("detail/匾額", "「聚義」兩個字寫得端端正正，落款處只有一個「笑」字。");
    set("objects", ([
        __DIR__"npc/evil_bandit" : 2,
    ]));
    set("map/area", "平陽寨");
    set("map/layer", "上寨");
    setup();
    replace_program(ROOM);
}
