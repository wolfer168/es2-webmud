// /d/luocheng/west_gate.c — 羅城：西城門。敘述：新寫。
// 區域文件見 docs/AREA_LUOCHENG.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "西城門");
    set("long", @LONG
城門半掩著﹐兩扇厚重的木門朝裡歪斜﹐門軸早已鏽死﹐推也推不動。門洞兩側的磚牆上黏著幾片發黃的封條﹐字跡糊成一團﹐依稀認得出一個「疫」字。城頭空蕩蕩的﹐旗桿上什麼也沒掛。
LONG
    );
    set("exits", ([
        "west" : __DIR__"road",
        "east" : __DIR__"west_street",
    ]));
    set("detail/封條", "封條上蓋著官府的朱印﹐字跡給雨水泡得糊成一團﹐只依稀認得出一個「疫」字。");
    set("map/area", "羅城");
    setup();
    replace_program(ROOM);
}
