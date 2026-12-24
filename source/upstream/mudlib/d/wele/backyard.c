// /d/wele/backyard.c — 白象寺：寺後院。敘述新寫（使用者確認，2026-12-24）。
// 寺後院：down 下羅漢陣（每人一套石室，見 maze/entry.c）。
// 區域文件見 docs/AREA_WELE.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "寺後院");
    set("long", @LONG
寺後院比前院清靜了許多，幾株老菩提樹枝葉交錯，地上掃得一塵不染。院子正中的石板地上嵌著一面鏽跡斑斑的銅蓋，蓋上鑄著十八尊小小的羅漢像，蓋緣的石縫裡隱約透出一股陰涼的地氣，教人不由得多看兩眼。
LONG
    );
    set("exits", ([
        "north" : __DIR__"hall",
        "east" : __DIR__"pavilion",
        "southwest" : __DIR__"kitchen",
        "down" : __DIR__"maze/entry",
    ]));
    set("detail/銅蓋", "銅蓋上鑄著十八尊小羅漢，蓋邊留著一道窄縫，底下一道石階幽幽地往下延伸，石縫裡透上來一股陰涼的地氣。");
    set("map/area", "白象寺");
    setup();
    replace_program(ROOM);
}
