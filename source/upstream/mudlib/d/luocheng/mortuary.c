// /d/luocheng/mortuary.c — 羅城：義莊。敘述：新寫。
// 收魂傘任務的起點（空空和尚、隨緣老道）；鬼王散殃在這裡出現，所以不是安全區。
// 區域文件見 docs/AREA_LUOCHENG.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "義莊");
    set("long", @LONG
義莊裡停滿了棺木﹐一排排擱在長凳上﹐大多連漆都沒上﹐棺頭貼的名條早已褪成白紙。正中設了一張簡陋的法壇﹐桌上擺著香爐、木魚和一疊黃符﹐爐裡的香灰還是新的。屋裡檀香混著霉味﹐叫人鼻子發酸。
LONG
    );
    set("exits", ([
        "south" : __DIR__"west_street",
    ]));
    set("detail/棺木", "棺木一口挨著一口﹐棺頭的名條褪得只剩白紙﹐也不知裡頭躺的是誰﹐家裡還有沒有人記得。");
    set("detail/法壇", "法壇上擺著香爐、木魚和一疊黃符﹐黃符上的字畫得歪歪扭扭﹐木魚倒是敲得發亮。");
    set("objects", ([
        __DIR__"npc/taoist_sui_yuan" : 1,
        __DIR__"npc/bonze_kong_kong" : 1,
    ]));
    set("map/area", "羅城");
    setup();
    replace_program(ROOM);
}
