// /d/chin/garden/lady_room.c — 紅衣女子（青邪宮後花園，舊站原文）。設計文件：docs/AREA_CHIN_WAR.md；由 tools/build_chin_garden.py 產生。

#include <ansi.h>
#include <room.h>

inherit ROOM;

void create()
{
    set("short", "紅衣女子");
    set("long", @LONG
你大膽地向神秘的紅衣女子靠了過去, 並全身緊張地戒備著..你見到柱子上刻著一些模糊的字, 你好奇的是紅衣女子身後那面牆上掛著的那幅畫像... 那張刀和劍痕遍布的小桌上是一把聖氣逼人銀光亂洩的短劍, 你忍不住向它多瞧了幾眼! 紅衣女子輕輕哼著你從未聽過的奇異小調, 你仔細地傾聽關於她淒美的故事...。
LONG
    );
    set("detail/畫像", "陰暗的小屋內的牆壁上有張畫像，不過這裡距離牆壁太遠，你看不太清楚。");
    set("detail/柱子", "柱子上刻著幾行模糊的字，依稀認得出一個「飛」字，其餘的都被刀痕劃花了。");
    set("detail/字", "柱子上刻著幾行模糊的字，依稀認得出一個「飛」字，其餘的都被刀痕劃花了。");
    set("exits", ([
        "back" : __DIR__"hut_inside",
    ]));
    set("objects", ([
        "/d/chin/npc/red_lady" : 1,
    ]));
    set("chin_garden", 1);    // 戰事的鬼物不進後花園
    set("map/area", "青邪宮");
    set("map/layer", "後花園");
    setup();
    replace_program(ROOM);
}
