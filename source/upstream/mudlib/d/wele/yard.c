// /d/wele/yard.c — 白象寺：練武坪。敘述新寫（使用者確認，2026-12-24）。
// 區域文件見 docs/AREA_WELE.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "練武坪");
    set("long", @LONG
眼前是一片寬闊的青石坪，石板上處處是被腳步踏出的淺坑，看得出百十年來不知多少武僧在此紮過馬步。坪邊一排木樁粗如人腰，樁身被拳掌打得斑斑駁駁。呼喝聲與拳腳破風聲此起彼落，倒不像佛門清淨地。
LONG
    );
    set("exits", ([
        "north" : __DIR__"tianwang",
        "south" : __DIR__"hall",
        "west" : __DIR__"bell",
        "east" : __DIR__"stele",
    ]));
    set("objects", ([
        __DIR__"npc/warrior_monk" : 2,
    ]));
    set("detail/木樁", "一排粗如人腰的木樁，樁身上打出一個個淺坑，有拳印，也有掌印，最深的幾處竟凹進去半寸。");
    set("map/area", "白象寺");
    setup();
    replace_program(ROOM);
}
