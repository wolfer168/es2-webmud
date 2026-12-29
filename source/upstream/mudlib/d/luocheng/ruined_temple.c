// /d/luocheng/ruined_temple.c — 羅城：破廟（荒廢的城隍廟），在東城門東邊。敘述：新寫。
// 2026-12-29 使用者指示：放城隍爺讓玩家復活，鬼魂向他報到（register）就能還陽。
// 區域文件見 docs/AREA_LUOCHENG.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "破廟");
    set("long", @LONG
這是一座荒廢多年的城隍廟﹐門楣上的匾額斜掛著﹐字跡早已剝落。殿中的城隍神像漆色斑駁﹐半邊臉給漏雨沖得發白﹐供桌翻倒在一旁﹐香爐裡積著厚厚的灰。殿角疊著幾口沒人收殮的薄棺﹐破了的窗紙給陰風吹得簌簌作響﹐一聲聲像有人在暗處嘆氣。
LONG
    );
    set("exits", ([
        "west" : __DIR__"east_gate",
    ]));
    set("detail/匾額", "匾額斜斜掛在門楣上﹐金漆剝得精光﹐只隱約認得出一個「城」字。");
    set("detail/神像", "城隍神像身穿官服﹐手捧笏板﹐漆色斑駁得厲害﹐一雙眼睛卻還描得清清楚楚﹐像是仍在看著廟裡的人。");
    set("detail/薄棺", "幾口薄棺疊在殿角﹐棺頭的名條褪得只剩白紙﹐也不知裡頭躺的是誰﹐家裡還有沒有人記得。");
    set("objects", ([
        __DIR__"npc/town_god" : 1,
    ]));
    set("no_fight", 1);
    set("map/area", "羅城");
    setup();
    replace_program(ROOM);
}
