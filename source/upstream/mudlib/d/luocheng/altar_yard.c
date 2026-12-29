// /d/luocheng/altar_yard.c — 羅城：法壇小院（原「義莊」，2026-12-29 使用者指示改名、換敘述）。敘述：新寫。
// 收魂傘任務的起點（空空和尚、隨緣老道）；鬼王散殃在這裡出現，所以不是安全區。
// 區域文件見 docs/AREA_LUOCHENG.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "法壇小院");
    set("long", @LONG
這原是一戶人家的小院﹐主人早不知去向﹐院門給拆下來架成了一張法壇﹐壇上擺著香爐、木魚和一疊黃符﹐爐裡的香灰還是新的。簷下牆角貼滿了歪歪扭扭的符紙﹐地上用硃砂畫了一個大圈﹐圈邊插著幾根桃木樁。檀香混著硃砂的氣味﹐倒把城裡的屍臭壓下去了幾分。
LONG
    );
    set("exits", ([
        "south" : __DIR__"west_street",
    ]));
    set("detail/法壇", "院門架在兩張長凳上當成法壇﹐上頭擺著香爐、木魚和一疊黃符﹐黃符上的字畫得歪歪扭扭﹐木魚倒是敲得發亮。");
    set("detail/符紙", "符紙貼得到處都是﹐有的倒著貼﹐有的畫到一半就停了筆﹐看得出畫符的人手不太穩。");
    set("detail/桃木樁", "桃木樁削得粗粗糙糙﹐繞著硃砂圈插了一圈﹐有幾根已經裂開了縫。");
    set("objects", ([
        __DIR__"npc/taoist_sui_yuan" : 1,
        __DIR__"npc/bonze_kong_kong" : 1,
    ]));
    set("map/area", "羅城");
    setup();
}

// 房間重置（reborn）時，還留在這裡的鬼王散殃帶著鬼將退回地縫（使用者指示，2026-12-29：
// 脫離戰鬥不會自己消失，只有房間重置才收走）；之後一僧一道照常重生。
void reset()
{
    foreach( object ob in all_inventory(this_object()) )
        if( base_name(ob) == "/d/luocheng/npc/san_yang" ) ob->retreat();
    ::reset();
}
