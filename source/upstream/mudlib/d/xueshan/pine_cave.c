// /d/xueshan/pine_cave.c — 雪山：小山洞。敘述：新寫。
// 設計：專案設計頁 snowmt/design/index.html（使用者確認，2027-01-01）；區域文件 docs/AREA_XUESHAN.md。

#include <room.h>


inherit ROOM;

void create()
{
    set("short", "小山洞");
    set("long", @LONG
洞不深，洞口被老松的枝椏遮去了大半，裡頭倒還乾爽，風雪吹不進來。地上鋪著一層乾草，角落裡幾塊燒黑的石頭圍成一圈，中間還積著些柴灰，想是進山的獵戶遇上大雪，在這裡避寒過夜。
LONG
    );
    set("exits", ([
        "out" : "/d/xueshan/old_pine",
    ]));
    set("map/area", "雪山");
    set("map/layer", "洞穴");
    setup();
    replace_program(ROOM);
}
