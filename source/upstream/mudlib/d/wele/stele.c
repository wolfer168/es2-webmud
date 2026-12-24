// /d/wele/stele.c — 白象寺：碑廊。敘述新寫（使用者確認，2026-12-24）。
// 區域文件見 docs/AREA_WELE.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "碑廊");
    set("long", @LONG
一道長廊沿著院牆曲折延伸，廊下立著一方方石碑，多是歷代方丈的碑記與御賜的詔文，有的字跡清晰如新，有的已風化得只剩幾道淺痕。廊柱的朱漆剝落了大半，石碑前卻供著新點的香燭，看得出寺僧對先人始終恭敬。
LONG
    );
    set("exits", ([
        "west" : __DIR__"yard",
        "south" : __DIR__"stupa",
    ]));
    set("objects", ([
        __DIR__"npc/stele_keeper" : 1,
    ]));
    set("detail/碑文", "碑文大多已經模糊，其中兩方還辨認得出：一方記著晦觀大師當年隻身入陵山，制服了為禍山民的野人；另一方記著莫悲大師在兆隱縣外的密林裡遇見雷獸，只將牠封在林中，並未取牠性命。");
    set("map/area", "白象寺");
    setup();
    replace_program(ROOM);
}
