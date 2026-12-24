// /d/wele/abbot.c — 白象寺：方丈室。敘述新寫（使用者確認，2026-12-24）。
// 方丈室：無念大師所在；out 回小涼亭。
// 區域文件見 docs/AREA_WELE.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "方丈室");
    set("long", @LONG
竹林深處一間小小的禪房，陳設簡單得近乎寒素，一張木榻、一張矮几、一個蒲團而已。牆上掛著一幅字，寫的是「佛武一如」四個大字，筆勢剛勁，像是用刀刻出來的。窗外竹影搖曳，偶爾傳來幾聲清脆的鳥鳴。
LONG
    );
    set("exits", ([
        "out" : __DIR__"pavilion",
    ]));
    set("objects", ([
        __DIR__"npc/abbot_wu_nian" : 1,
    ]));
    set("detail/字", "「佛武一如」四個字筆勢剛勁，像是用刀刻出來的，落款只有一個「念」字。");
    set("map/area", "白象寺");
    setup();
    replace_program(ROOM);
}
