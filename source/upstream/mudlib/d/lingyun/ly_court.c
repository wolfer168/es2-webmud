// /d/lingyun/ly_court.c — 靈雲觀：中庭。敘述：新寫。
// 設計：專案設計頁 sanyan/design/index.html（使用者確認，2027-01-02）；區域文件 docs/AREA_SANYAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "中庭");
    set("long", @LONG
中庭四四方方，正中一座石砌的八卦台，台面刻著八方卦象，被來往的腳步磨得光滑。四周屋簷下掛著一串串銅鈴，鈴舌上都繫著黃紙符，山風掠過時叮噹作響，聲音清脆悠長，聽得人心神一靜。
LONG
    );
    set("exits", ([
        "south" : "/d/lingyun/ly_yard",
        "north" : "/d/lingyun/ly_terrace",
        "east" : "/d/lingyun/ly_corridor",
    ]));
    set("objects", ([
        "/d/lingyun/npc/lingyun_disciple" : 2,
    ]));
    set("detail/八卦台", "石砌的八卦台四四方方﹐台面刻著八方卦象﹐被來往的腳步磨得光滑。");
    set("outdoors", "lingyun");
    set("map/area", "靈雲觀");
    setup();
    replace_program(ROOM);
}
