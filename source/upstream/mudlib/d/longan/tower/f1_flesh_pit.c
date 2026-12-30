// /d/longan/tower/f1_flesh_pit.c — 妖塔一層：爛肉坑。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>

inherit ROOM;

#include "tower.h"

void create()
{
    set("short", "爛肉坑");
    set("long", @LONG
石板在這裡塌出一個大坑，坑裡堆著說不出是什麼的東西，有毛有皮，大半已爛成一灘黑泥，蒼蠅卻一隻也沒有。腥臭一陣陣往上冒，熏得人眼睛發酸。坑沿的石頭上留著幾道新鮮的爪痕，像有什麼剛從坑底爬了出去。
LONG
    );
    set("exits", ([
        "west" : __DIR__"f1_bone_passage",
        "east" : __DIR__"f1_blood_trough",
        "north" : __DIR__"f1_skin_rack",
    ]));
    set("map/area", "妖塔");
    set("map/layer", "一層");
    setup();
}
