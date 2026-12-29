// /d/luocheng/east_gate.c — 羅城：東城門。敘述：新寫。
// 區域文件見 docs/AREA_LUOCHENG.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "東城門");
    set("long", @LONG
東城門比西門小了一號﹐一扇門板倒在地上﹐另一扇斜掛在門軸上﹐一碰就吱呀作響。城外地勢漸漸隆起﹐幾座山峰並肩而立﹐峰頂終年罩著灰白的雲氣。門根下的泥地裡﹐有一道焦黑的拖痕一直延伸到荒地裡去。
LONG
    );
    set("exits", ([
        "west" : __DIR__"east_street2",
        "east" : __DIR__"ruined_temple",
        "northeast" : __DIR__"mountain_foot",
        "southeast" : __DIR__"burning_pit",
    ]));
    set("detail/拖痕", "拖痕又寬又黑﹐像是有什麼沉重的東西給一路拖了過去﹐一直延伸到東南邊的荒地。");
    set("map/area", "羅城");
    setup();
    replace_program(ROOM);
}
