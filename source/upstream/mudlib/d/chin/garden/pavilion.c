// /d/chin/garden/pavilion.c — 半塌涼亭（青邪宮後花園，新寫）。設計文件：docs/AREA_CHIN_WAR.md；由 tools/build_chin_garden.py 產生。

#include <ansi.h>
#include <room.h>

inherit ROOM;

void create()
{
    set("short", "半塌涼亭");
    set("long", @LONG
一座八角涼亭塌了半邊，亭頂的琉璃瓦碎了一地，瓦縫裏長出細細的野草。亭中石桌上擺著一局殘棋，棋子被掃落大半，剩下的幾枚還留在原位，彷彿下棋的人起身應敵，就再也沒有回來。
LONG
    );
    set("detail/殘棋", "黑子把白子圍得只剩一口氣，下黑子的人卻再也沒有落下最後一手。");
    set("exits", ([
        "south" : __DIR__"banquet_ruin",
    ]));
    set("outdoors", "chin");
    set("chin_garden", 1);    // 戰事的鬼物不進後花園
    set("map/area", "青邪宮");
    set("map/layer", "後花園");
    setup();
    replace_program(ROOM);
}
