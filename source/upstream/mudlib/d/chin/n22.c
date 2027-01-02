// /d/chin/n22.c — 青邪宮哭笑門鎮心（N22）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

/* 北牆的石門通往後花園（/d/chin/garden/path）。平時關著：出口看不見，往北走只會碰壁（舊站原句「你必須先把石門打開﹗」）。
   劉乙忘玄看過血衣才揮袖開門；開關狀態記在後花園的小徑（path.c 的 query_gate_open()），見 docs/AREA_CHIN_WAR.md。 */
#define GARDEN_PATH "/d/chin/garden/path"

void init()
{
    ::init();
    add_action("do_north", "go");
    add_action("do_north", "north");
}

private int gate_open()
{
    return GARDEN_PATH->query_gate_open();
}

int do_north(string arg)
{
    string dir = query_verb() == "go" ? arg : query_verb();

    if( dir != "north" || gate_open() ) return 0;
    write("你必須先把石門打開﹗\n");
    return 1;
}

varargs mixed query(string prop, int raw)
{
    mixed data = ::query(prop, raw);
    mapping shown;

    if( raw || (prop != "exits" && prop != "exits/north") || gate_open() ) return data;
    if( prop == "exits/north" ) return 0;
    if( !mapp(data) ) return data;
    shown = ([]);
    foreach(string dir, mixed dest in data)
        if( dir != "north" ) shown[dir] = dest;
    return shown;
}


void create()
{
    set("short", "青邪宮哭笑門鎮心");
    set("long", @LONG
你走進了一間富麗堂皇寶氣四射的巨大華廳，這裡正是哭笑門的傳武重地，哭笑門門主──降天山劉乙忘玄親自坐鎮此處！傳說這裡乃青邪神宮龍穴所在之地，東西兩根通天大柱乃通天貫地之兆，中央巨大八卦朝陽背陰為日月無極之相，大廳最底之處一面擎天巨石門內靈氣湧現不可扼止，看來青邪神宮百年來太平之秘盡在此處！
LONG
    );
    set("detail/石門", "大廳最底之處一面擎天巨石門，門縫裡隱隱透出一股寒氣，門上看不到門環，也找不到可以使力的地方。");
    set("exits", ([
        "south" : __DIR__"n24",
        "north" : "/d/chin/garden/path",
    ]));
    set("objects", ([
        "/d/chin/npc/liuye_the_master_of_grimace" : 1,
    ]));
    set("map/area", "青邪宮");
    setup();
}
