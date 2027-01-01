// /d/xueshan/secret_cave.c — 雪山：神秘洞穴。敘述：舊資料（全文引用）。
// 設計：專案設計頁 snowmt/design/index.html（使用者確認，2027-01-01）；區域文件 docs/AREA_XUESHAN.md。

#include <room.h>


inherit ROOM;

void create()
{
    set("short", "神秘洞穴");
    set("long", @LONG
幾道陽光從石壁的縫隙中透了進來, 所以你勉強可以看得清. 環顧四周, 石壁上似乎有幾個極其模糊的字。
LONG
    );
    set("exits", ([
        "out" : "/d/xueshan/summit",
    ]));
    set("objects", ([
        __DIR__"npc/python" : 1,
    ]));
    set("detail/字", "石壁上的字跡模糊得厲害﹐怎麼也看不出寫了些什麼。");
    set("map/area", "雪山");
    set("map/layer", "洞穴");
    setup();
    replace_program(ROOM);
}
