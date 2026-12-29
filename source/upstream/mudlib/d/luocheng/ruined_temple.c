// /d/luocheng/ruined_temple.c — 羅城：破廟（荒廢的城隍廟）。敘述：新寫（2026-12-29 由義莊改為破廟，使用者指示）。
// 收魂傘任務的起點（空空和尚、隨緣老道）；城隍爺坐鎮，鬼魂向他報到（register）就能還陽；鬼王散殃在這裡出現，所以不是安全區。
// 區域文件見 docs/AREA_LUOCHENG.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "破廟");
    set("long", @LONG
這是一座荒廢多年的城隍廟﹐門楣上的匾額斜掛著﹐字跡早已剝落。殿中的城隍神像漆色斑駁﹐半邊臉給漏雨沖得發白﹐神像前卻設了一張簡陋的法壇﹐香爐、木魚和一疊黃符擱在上頭﹐爐裡的香灰還是新的。殿角疊著幾口沒人收殮的薄棺﹐檀香混著霉味﹐叫人鼻子發酸。
LONG
    );
    set("exits", ([
        "south" : __DIR__"west_street",
    ]));
    set("detail/匾額", "匾額斜斜掛在門楣上﹐金漆剝得精光﹐只隱約認得出一個「城」字。");
    set("detail/神像", "城隍神像身穿官服﹐手捧笏板﹐漆色斑駁得厲害﹐一雙眼睛卻還描得清清楚楚﹐像是仍在看著廟裡的人。");
    set("detail/法壇", "法壇上擺著香爐、木魚和一疊黃符﹐黃符上的字畫得歪歪扭扭﹐木魚倒是敲得發亮。");
    set("detail/薄棺", "幾口薄棺疊在殿角﹐棺頭的名條褪得只剩白紙﹐也不知裡頭躺的是誰﹐家裡還有沒有人記得。");
    set("objects", ([
        __DIR__"npc/taoist_sui_yuan" : 1,
        __DIR__"npc/bonze_kong_kong" : 1,
        __DIR__"npc/town_god" : 1,
    ]));
    set("map/area", "羅城");
    setup();
    replace_program(ROOM);
}
