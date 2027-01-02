// /d/lingyun/ly_gate.c — 靈雲觀：靈雲觀山門。敘述：新寫。
// 設計：專案設計頁 sanyan/design/index.html（使用者確認，2027-01-02）；區域文件 docs/AREA_SANYAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "靈雲觀山門");
    set("long", @LONG
山坡上一座青石牌樓迎面而立，橫樑刻著「靈雲觀」三個大字，兩側石柱上刻著一副對聯，字跡被香火熏得發黑。牌樓後粉牆圍起整座道觀，門扉半掩，院裡隱約傳來整齊的呼喝聲。
LONG
    );
    set("exits", ([
        "westdown" : "/d/lingyun/ly_steps",
        "north" : "/d/lingyun/ly_yard",
    ]));
    set("detail/對聯", "石柱上刻著一副對聯：「五雷鎮邪歸正道﹐三箭驅魔護蒼生。」字跡被香火熏得發黑。");
    set("outdoors", "lingyun");
    set("map/area", "靈雲觀");
    setup();
    replace_program(ROOM);
}
