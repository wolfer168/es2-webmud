// /d/npc/obj/dragon_pearl.c — 九轉異龍珠（舊站，龍安黑龍體內的寶珠）。龍安、水月村兩區都用到，所以放 /d/npc/obj/（2026-12-30 由 d/longan/npc/obj/ 搬來）。
// 在湖底洞或洞底把珠子一滾 (roll)，就會被送回湖邊（舊站）。
// 交給水月村余天山（連同雍和首）換獸骨盔（雍和任務，2026-12-30）；交給衛國珠寶商人換龍吟指環：等衛國鎮做好再接。
// 區域文件見 docs/AREA_LONGAN.md。

inherit ITEM;

void init()
{
    add_action("do_roll", "roll");
}

void create()
{
    set_name("九轉異龍珠", ({ "dragon pearl", "pearl" }));
    set_weight(100);
    if( !clonep() ) {
        set("unit", "顆");
        set("value", 0);
        set("long", "一顆鴿蛋大小的珠子，通體烏黑，裡頭卻像有一縷光在打轉，轉了一圈又一圈，看久了頭都暈了。捧在掌心沉甸甸的，隱隱還帶著一股魚腥味。據說只要在湖底把它一滾 (roll)，便能出得去。\n");
    }
    setup();
}

int do_roll(string arg)
{
    object me = this_player();
    string here;

    if( !arg || (!id(arg) && arg != "珠子" && arg != "九轉異龍珠") ) return 0;   // 舊站打 roll 珠子
    if( environment() != me ) return notify_fail("你得先把珠子拿在手上。\n");
    here = base_name(environment(me));
    if( here != "/d/longan/lake_cave" && here != "/d/longan/cave_bottom" ) {
        message_vision("$N把九轉異龍珠放在掌心滾了滾，珠子裡的光轉了幾圈，又暗了下去。\n", me);
        return 1;
    }
    if( me->is_busy() || me->is_fighting() ) return notify_fail("你現在沒空。\n");
    tell_object(me, "你用力轉動珠子，閃過一道刺眼的亮光！\n");   // 舊站原文
    message("vision", me->name() + "用力轉動一顆珠子，一道刺眼的亮光閃過，" + me->name() + "就不見了。\n", environment(me), me);
    me->move("/d/longan/lakeshore");
    message("vision", "湖面上嘩啦一聲水花四濺，" + me->name() + "被一道水柱托上了岸。\n", environment(me), me);
    return 1;
}
