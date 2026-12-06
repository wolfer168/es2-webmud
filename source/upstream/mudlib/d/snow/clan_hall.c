// /d/snow/clan_hall.c — 幫派大廳（範本）。設計見 docs/CLAN_HALL.md（使用者指示，2026-12-06）。
// 每個幫派各一份複本，從雪亭鎮廣場西邊憑幫派信物進來；出口由 /daemon/misc/clan_d.c 接上：
// west 藥舖、north 庫房、east 演武場、out 雪亭鎮廣場中央。
// 大廳可存成起點；每個幫派的大廳各掛一面幫派佈告欄（/daemon/board/clan_board.c，由 clan_d 掛上）。

#include <room.h>

inherit ROOM;

#include "/d/snow/clan_room.h"

void create()
{
    set("short", "大廳");
    set("long", @LONG
大廳寬敞軒昂，正中一張紫檀長案，案後高懸一方匾額，筆力沉雄，墨色早已沁入木理。兩側太師椅排得整整齊齊，扶手被磨得油亮，想見平日議事時人來人往。廊下飄著淡淡的檀香，教人一跨進門檻，便不自覺放輕了腳步。
LONG
    );
    set("no_recall", 1);    // 佈有禁制，陰風飛不進來也飛不出去（其他法術照常）
    set("no_fight", 1);
    // 可以存成起點（save），效果同客棧；不繼承客棧，免得每一份複本都登記成驛站（使用者指示，2026-12-07）。
    set("valid_startroom", 1);
    set("objects", ([ "/d/snow/obj/pot" : 1 ]));     // 雪亭廣場同款大水缸，重置時補滿水
    setup();
}
