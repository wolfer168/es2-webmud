// /d/clan/train_s.c — 南練功房（範本）。設計見 docs/CLAN_HALL.md（使用者指示，2026-12-07）。
// 出口由 /daemon/misc/clan_d.c 接上：north 東演武場；回復精氣神、減疲勞（/d/clan/train_room.h）。

#include <room.h>

inherit ROOM;

#include "/d/clan/clan_room.h"
#include "/d/clan/train_room.h"

void create()
{
    set("short", "南練功房");
    set("long", @LONG
南邊的練功房與北邊那間一般清靜，地上整整齊齊排著蒲團，四角各擱一隻銅爐，線香的青煙在樑下繚繞不散。屋裡靜得聽得見自己的呼吸，只覺一股暖意自丹田緩緩散開，渾身說不出的舒泰。
LONG
    );
    set("no_recall", 1);    // 佈有禁制，陰風飛不進來也飛不出去（其他法術照常）
    setup();
}
