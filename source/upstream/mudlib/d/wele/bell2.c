// /d/wele/bell2.c — 白象寺：懸鐘閣。敘述新寫（使用者確認，2026-12-24）。
// 區域文件見 docs/AREA_WELE.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "懸鐘閣");
    set("long", @LONG
窄陡的木梯盡頭是小鐘樓的頂層，四面只圍著齊胸高的木欄，山風從欄間穿過，吹得簷下銅鈴叮噹亂響。從這裡望出去，寺裡的殿宇屋脊一重接著一重，練武坪上操練的武僧小得像一粒粒豆子。
LONG
    );
    set("exits", ([
        "down" : __DIR__"bell",
    ]));
    set("map/area", "白象寺");
    set("map/layer", "樓上");
    setup();
    replace_program(ROOM);
}
