// /d/lingyun/ly_steps.c — 靈雲觀：石徑。敘述：新寫。
// 設計：專案設計頁 sanyan/design/index.html（使用者確認，2027-01-02）；區域文件 docs/AREA_SANYAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "石徑");
    set("long", @LONG
石階依著山勢一折一轉往上攀，兩旁古柏夾道，樹皮皴裂如鱗，濃蔭把石階遮得一片清涼。谷中的硫磺氣味到這裡已經聞不見了，只剩松柏的清香，山上不時飄下幾聲悠遠的鐘響。
LONG
    );
    set("exits", ([
        "westdown" : "/d/sanyan/mountain_road",
        "eastup" : "/d/lingyun/ly_gate",
    ]));
    set("outdoors", "lingyun");
    set("map/area", "靈雲觀");
    setup();
    replace_program(ROOM);
}
