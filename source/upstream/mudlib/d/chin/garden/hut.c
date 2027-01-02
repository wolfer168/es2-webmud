// /d/chin/garden/hut.c — 破舊小屋（青邪宮後花園，舊站原文）。設計文件：docs/AREA_CHIN_WAR.md；由 tools/build_chin_garden.py 產生。

#include <ansi.h>
#include <room.h>

inherit ROOM;

void create()
{
    set("short", "破舊小屋");
    set("long", @LONG
這是一間位在小徑東邊的破舊小屋, 小屋的門半掩著, 當有風吹過小屋的門就會發出淒涼的嘎嘎聲..小屋前的臺階上隱隱露出青光, 四周的雜草叢生, 令人目驚心的是小屋左壁上那一灘血紅的黑血..突然風一停, 你仔細傾聽, 小屋內似乎傳來陣陣哀怨淒清的女人歌聲!
LONG
    );
    set("detail/臺階", "臺階的石縫裡隱隱透出一層青光，湊近了卻又看不出是從哪裡來的。");
    set("detail/黑血", "一灘早已乾透的黑血，從牆腳一路潑到屋簷下，看得出當年流血的人傷得極重。");
    set("exits", ([
        "west" : __DIR__"path",
        "enter" : __DIR__"hut_inside",
    ]));
    set("outdoors", "chin");
    set("chin_garden", 1);    // 戰事的鬼物不進後花園
    set("map/area", "青邪宮");
    set("map/layer", "後花園");
    setup();
    replace_program(ROOM);
}
