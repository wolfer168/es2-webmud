// /d/chin/garden/path.c — 哭笑門外小徑（青邪宮後花園，舊站原文）。設計文件：docs/AREA_CHIN_WAR.md；由 tools/build_chin_garden.py 產生。

#include <ansi.h>
#include <room.h>

inherit ROOM;

#define WAR_D "/daemon/misc/chin_war_d"
#define GATE_SECS 600    // 石門開著的時間（秒）

void init()
{
    ::init();
    add_action("do_swing", "swing");
    add_action("do_south", "south");
    add_action("do_south", "go");
}

/* 石門（哭笑門鎮心 n22 北牆）：只能從外面開，劉乙忘玄看過血衣才揮袖開門（劉乙忘玄檔 accept_object）；
   從這一側要開，得用清風刀照著門上的刀痕揮一刀（舊站原文，使用者指示，2027-01-03）。
   開著的時候兩邊都能走；青邪封鬼戰事進行中，石門整場都開著（/daemon/misc/chin_war_d）。
   開關狀態記在這間房間，鎮心（n22）看這裡決定北邊的出口。 */
#define N22 "/d/chin/n22"

static int gate_open;

int query_gate_open() { return gate_open; }

private void gate_msg(string msg)
{
    object n22 = find_object(N22);

    tell_room(this_object(), msg);
    if( objectp(n22) ) tell_room(n22, msg);
}

// secs > 0：開 secs 秒後自己關上；0：一直開著，等 close_gate()。
void open_gate(int secs)
{
    remove_call_out("close_gate");
    gate_open = 1;
    if( secs > 0 ) call_out("close_gate", secs);
}

void close_gate()
{
    remove_call_out("close_gate");
    if( !gate_open ) return;
    if( WAR_D->query_running() ) return;     // 戰事中石門開著，收兵時才關
    gate_open = 0;
    gate_msg("石門發出一陣沉悶的聲響﹐緩緩地闔上了。\n");
}

int do_swing(string arg)
{
    object me = this_player(), blade;

    if( !arg ) return notify_fail("你要揮舞什麼？\n");
    blade = present(arg, me);
    if( !objectp(blade) || !blade->id(arg) ) return notify_fail("你身上沒有這樣東西。\n");
    if( base_name(blade) != "/d/chin/obj/wind_power_blade" )
        return notify_fail("你揮了幾下﹐" + blade->name() + "怎麼也砍不出門上那樣的痕跡。\n");
    if( me->is_busy() || me->is_fighting() )
        return notify_fail("你現在沒有辦法這麼做。\n");
    if( gate_open ) return notify_fail("石門已經開著了。\n");
    tell_object(me, "你揮舞著手中的清風刀，試圖砍出同樣的痕跡 ...\n");
    message("vision", me->name() + "揮舞著手中的清風刀﹐對著石門上的刀痕比劃。\n", this_object(), ({ me }));
    tell_room(this_object(), HIC "就在" + me->name() + "手中清風刀划過門上的痕跡時，一道耀眼的青光迸發而出。\n" NOR);
    open_gate(GATE_SECS);
    gate_msg("石門發出沉悶的聲響﹐緩緩地打開了！\n");
    return 1;
}

// 石門關著：往南的出口看不見，也走不過去。
int do_south(string arg)
{
    string dir = query_verb() == "go" ? arg : query_verb();

    if( dir != "south" || gate_open || this_player()->query("chin_war_ghost") ) return 0;
    write("石門緊緊地闔著﹐你推了幾下﹐紋絲不動。\n");
    return 1;
}

varargs mixed query(string prop, int raw)
{
    mixed data = ::query(prop, raw);
    mapping shown;

    if( raw || gate_open ) return data;
    if( prop == "exits/south" ) return 0;
    if( prop == "exits" && mapp(data) ) {
        shown = ([]);
        foreach(string dir, mixed dest in data)
            if( dir != "south" ) shown[dir] = dest;
        return shown;
    }
    return data;
}

void create()
{
    set("short", "哭笑門外小徑");
    set("long", @LONG
原來石門的北邊是條邪氣衝天荒涼枯澀的黃土小徑..你只見到這條景物蕭條的羊腸小徑遠遠通到看不到盡頭的北方..你仔細觀察小徑四周, 野草遍生、枯葉零落、屍臭刺鼻、野鴉亂啼..充滿了難以記數的不吉之象! 路旁擺著一個貼著大乘十戒符的骯髒水缸, 水面上布滿了一堆又肥又大的水蛭, 由缸壁脫落的痕跡來算, 這個地區已被遺棄近十年了..。
LONG
    );
    set("detail/石門", "一面擎天的巨石門，從這一頭看不到門環，也找不到可以使力的地方。你忽然發現石門左下的一處類似機關的地方好像有一道刀痕。");
    set("detail/刀痕", "是口寶刀砍過後留下的痕跡，如果有同樣的刀，可以揮舞 (swing) 看看。");
    set("exits", ([
        "east" : __DIR__"hut",
        "north" : __DIR__"wild_path",
        "south" : "/d/chin/n22",
    ]));
    set("objects", ([
        "/d/chin/npc/ghost_crow" : 4,
        "/d/chin/obj/ten_pot" : 1,
    ]));
    set("outdoors", "chin");
    set("chin_garden", 1);    // 戰事的鬼物不進後花園
    set("map/area", "青邪宮");
    set("map/layer", "後花園");
    setup();
}
