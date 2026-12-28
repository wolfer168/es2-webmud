// /d/luocheng/mountain_path.c — 羅城（六甲山）：山路。敘述：新寫。
// 區域文件見 docs/AREA_LUOCHENG.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "山路");
    set("long", @LONG
石級到這裡斷斷續續﹐有些地方只剩幾塊鬆動的石頭﹐踩上去喀啦作響。山風從谷口一陣陣灌上來﹐吹得人身上發冷。抬頭望去﹐幾座山峰各據一方﹐峰與峰之間隔著深谷﹐只有窄窄的山脊相連。
LONG
    );
    set("exits", ([
        "southdown" : __DIR__"mountain_foot",
        "northwestup" : __DIR__"peak_chen",
        "northeastup" : __DIR__"peak_shen",
    ]));
    set("map/area", "六甲山");
    setup();
    replace_program(ROOM);
}
