// /d/pingyang/obj/war_drum.c — 軍鼓：「平陽密函」丙線，宗定遠出兵時擺在碎石坡（docs/AREA_PINGYANG.md）。
// 只有交出密函的人敲得響；敲三通開戰，由 /daemon/misc/pingyang_war_d.c 處理。

inherit ITEM;

#define PINGYANG_WAR_D "/daemon/misc/pingyang_war_d"

void create()
{
    set_name("軍鼓", ({ "war drum", "drum" }));
    set_weight(60000);
    set("unit", "面");
    set("no_get", "這面軍鼓連著鼓架，沉得搬不動。\n");
    set("value", 0);
    set("long", "一面牛皮大鼓，鼓架斜插著兩根鼓槌，山下的大軍正等著鼓聲為號，敲 (knock) 三通便是進兵的信號。\n");
    setup();
}

void init()
{
    add_action("do_knock", "knock");
}

int do_knock(string arg)
{
    if( !arg || !id(arg) && arg != "軍鼓" && arg != "鼓" ) return 0;
    return PINGYANG_WAR_D->knock_drum(this_player(), this_object());
}
