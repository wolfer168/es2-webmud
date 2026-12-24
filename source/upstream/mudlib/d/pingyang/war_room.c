// /d/pingyang/war_room.c — 平陽山：軍議堂。敘述：新寫。
// 區域文件見 docs/AREA_PINGYANG.md。

#include <room.h>
#include <ansi.h>
#include "/d/pingyang/pingyang.h"

inherit ROOM;

void init()
{
    ::init();
    add_action("do_get", "get");
}

// look 沙盤：看出平陽寨要攻打武威軍營，之後才找得到壓在沙盤底下的密函（docs/AREA_PINGYANG.md）。
varargs string look_table(mixed unused)
{
    object me = this_player();

    if( objectp(me) && userp(me) ) {
        me->set_temp("pingyang/saw_table", 1);
        call_out("table_hint", 0, me);
    }
    return "沙盤捏出一座插著「武」字軍旗的營寨，兵分三路直指中軍大帳。";
}

void table_hint(object me)
{
    if( !objectp(me) || environment(me) != this_object() ) return;
    tell_object(me, CYN "你心頭一凜：平陽寨這是要傾巢而出，直取武威軍營！\n" NOR);
}

varargs string look_letter(mixed unused)
{
    object me = this_player();

    if( !objectp(me) || !me->query_temp("pingyang/saw_table") )
        return "你沒看見什麼信。";
    if( !PINGYANG_WAR_D->letter_available() )
        return "沙盤底下空空的，什麼也沒有。";
    return "沙盤一角壓著一封火漆封口的信，信就壓在沙盤底下，伸手便取得到 (get)。";
}

int do_get(string arg)
{
    object me = this_player();

    if( !arg || (arg != "密函" && arg != "信" && arg != "letter") ) return 0;
    if( !me->query_temp("pingyang/saw_table") ) return 0;
    if( !PINGYANG_WAR_D->letter_available() ) {
        write("沙盤底下空空的，什麼也沒有。\n");
        return 1;
    }
    if( me->is_busy() || me->is_fighting() ) {
        write("你現在騰不出手來。\n");
        return 1;
    }
    PINGYANG_WAR_D->take_letter(me, this_object());
    return 1;
}

void create()
{
    set("short", "軍議堂");
    set("long", @LONG
堂中央擺著一座大沙盤，沙土堆出了山川道路，上面插著密密麻麻的小旗。四壁掛滿了地圖，墨跡有新有舊，案上攤著幾卷兵書，燭火映得字影搖晃。堂裡安靜得聽得見燭芯爆裂的聲音。
LONG
    );
    set("exits", ([
        "west" : __DIR__"hall",
    ]));
    set("detail/沙盤", (: look_table :));
    set("detail/密函", (: look_letter :));
    set("detail/信", (: look_letter :));
    set("detail/地圖", "四壁的地圖畫的是方圓百里的山川道路，往武威軍營那一帶的墨跡最新，圈圈點點地標滿了記號。");
    set("objects", ([
        __DIR__"npc/feng_tzu_yen" : 1,
        __DIR__"npc/evil_bandit" : 1,
    ]));
    set("map/area", "平陽寨");
    set("map/layer", "上寨");
    setup();
}
