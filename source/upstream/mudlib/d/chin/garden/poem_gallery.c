// /d/chin/garden/poem_gallery.c — 題壁長廊（青邪宮後花園，新寫）。設計文件：docs/AREA_CHIN_WAR.md；由 tools/build_chin_garden.py 產生。

#include <ansi.h>
#include <room.h>

inherit ROOM;

void create()
{
    set("short", "題壁長廊");
    set("long", @LONG
一條長廊沿著園牆蜿蜒而去，廊柱漆色剝落，半數已經倒下。牆上題滿了詩句與署名，都是當年赴會的各路豪客留下的，墨跡之上卻潑著一道道暗褐色的痕跡，把許多名字蓋得再也認不出來。
LONG
    );
    set("detail/題字", "字跡龍飛鳳舞，認得出的名號裡有幾個你聽說過，都是三十年前就在江湖上銷聲匿跡的人物。");
    set("exits", ([
        "west" : __DIR__"waste_garden",
    ]));
    set("outdoors", "chin");
    set("chin_garden", 1);    // 戰事的鬼物不進後花園
    set("map/area", "青邪宮");
    set("map/layer", "後花園");
    setup();
    replace_program(ROOM);
}
