// /d/chin/garden/hut_inside.c — 小屋內（青邪宮後花園，舊站原文）。設計文件：docs/AREA_CHIN_WAR.md；由 tools/build_chin_garden.py 產生。

#include <ansi.h>
#include <room.h>

inherit ROOM;

#define WAR_D "/daemon/misc/chin_war_d"
#define GATE_SECS 600    // 石門開著的時間（秒）

void init()
{
    ::init();
    add_action("do_search", "search");
}

/* search 畫像：畫像後面藏著清風刀（舊站原文）。
   要先聽紅衣女子說過那件事（她看過血衣、大叫「他沒死」，記號 chin/red_lady_told，見 /d/chin/npc/red_lady.c）；
   一次重置只找得到一把。 */
static int blade_taken;

void reset()
{
    ::reset();
    blade_taken = 0;
}

int do_search(string arg)
{
    object me = this_player(), blade;

    if( arg != "畫像" ) return 0;
    if( me->is_busy() || me->is_fighting() )
        return notify_fail("你現在沒有辦法這麼做。\n");
    if( !me->query_temp("chin/red_lady_told") || blade_taken ) {
        tell_object(me, "你在畫像四周摸索了一陣﹐除了一手的灰塵﹐什麼也沒找到。\n");
        return 1;
    }
    blade = new("/d/chin/obj/wind_power_blade");
    blade_taken = 1;
    if( blade->move(me) ) tell_object(me, "你在畫像後面發現了一柄寶刀﹐順手取了下來。\n");
    else if( blade->move(this_object()) ) tell_object(me, "你在畫像後面發現了一柄寶刀﹐可是你拿不動了﹐寶刀「噹」的一聲落在地上。\n");
    else { destruct(blade); blade_taken = 0; return 1; }
    message("vision", me->name() + "掀開牆上的畫像﹐從後面找出了一柄刀。\n", this_object(), ({ me }));
    return 1;
}

void create()
{
    set("short", "小屋內");
    set("long", @LONG
你摸黑走進小屋的內部, 突然一陣強烈的殺氣和屍臭襲捲了你的全身!!你不由自主地退了幾步, 卻被地下一團軟綿綿的東西絆倒..你慌張地站起來, 發現自己的臉上濕濕黏黏的, 似乎是沾上了什麼..當你正慌亂不定時, 一股掌風像個火球似地落在你身前! 啪! 一聲, 將一盞油燈打燃了起來! 你順著微弱的燈光看去, 只見地上躺滿了屍體, 每張臉上的眼珠都被人剖了下來! 一張小桌斜斜地攤在你前方, 桌上的刀痕多的讓你心寒..你很奇怪地想著小徑和此地的年歲似乎充滿矛盾....再向前看去, 你見到一名紅衣女子倚在小屋東面的木柱旁, 她低著頭喃喃低語, 你聽不清楚她說些什麼, 但由她一手揮掌燃燈的功夫看來, 她與青邪小徑的戰亂定有非同小可的關聯!!
LONG
    );
    set("detail/屍體", "地上橫七豎八躺著好幾具屍體，衣著各不相同，每張臉上的眼珠都被剖了下來，看得你背脊發涼。");
    set("detail/油燈", "一盞粗陶油燈，燈芯短得只剩一截，火光忽明忽暗。");
    set("detail/小桌", "一張斜斜攤著的小桌，桌面上刀痕交錯，一道疊著一道，數也數不清。");
    set("detail/畫像", "上面畫的是一位舞刀的俊美少年，畫的一角有些翹開了，後面好像有甚麼東西，可以搜 (search) 看看。");
    set("exits", ([
        "leave" : __DIR__"hut",
        "near" : __DIR__"lady_room",
    ]));
    set("objects", ([
        "/d/chin/npc/hurt_fighter" : 5,
    ]));
    set("chin_garden", 1);    // 戰事的鬼物不進後花園
    set("map/area", "青邪宮");
    set("map/layer", "後花園");
    setup();
}
