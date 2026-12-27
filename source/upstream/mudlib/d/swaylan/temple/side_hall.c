// /d/swaylan/temple/side_hall.c — 寶蓮寺（AC12）。房間敘述依設計表需求撰寫。

#include <room.h>
#include <ansi.h>

inherit ROOM;

string look_sweep();

void create()
{
    set("short", "側殿");
    set("long", @LONG
正殿旁的一間偏殿，殿中供著幾尊小小的菩薩像，案前的功德箱漆色斑駁，投錢的縫口被摸得發亮。信眾在這裡點燈添油，佛前一排長明燈火光搖曳，燈油的氣味混著檀香，在殿裡靜靜瀰漫。
LONG
    );
    set("exits", ([
        "southwest" : __DIR__"gate",
        "north" : __DIR__"main_hall",
    ]));
    set("map/area", "水嵐縣");
    set("detail/檀香", (: look_sweep :));
    setup();
}

// ------------------------------------------------------------------
// 迷羅香法學法任務（三選二，使用者定案，2026-12-27）：接了無想禪師的任務才找得到香材。
// ------------------------------------------------------------------
#define GATHER_ITEM "/d/swaylan/temple/obj/incense_dust"
#define GATHER_GOT  "bonze_adv/incense_got/dust"

private int can_gather(object me)
{
    return objectp(me) && me->query("bonze_adv/incense_magic") == 1 && !me->query(GATHER_GOT);
}

string look_sweep()
{
    if( can_gather(this_player()) )
        return "檀香的氣味是從佛龕底下透出來的﹐那裡積著一層多年落下的陳年香屑﹐可以掃 (sweep) 起一些。\n";
    return "檀香混著燈油的氣味﹐在殿裡淡淡地散著。\n";
}

void init()
{
    add_action("do_sweep", "sweep");
}

int do_sweep(string arg)
{
    object me = this_player();

    if( !arg || member_array(arg, ({ "香屑", "陳年香屑", "檀香", "dust" })) < 0 ) return 0;
    if( !can_gather(me) ) return notify_fail("佛龕底下打掃得乾乾淨淨﹐沒什麼好掃的。\n");
    if( present("incense dust", me) ) return notify_fail("你身上已經有一撮香屑了。\n");
    new(GATHER_ITEM)->move(me);
    message_vision(CYN "$N俯身探進佛龕底下﹐用衣袖輕輕掃起一撮陳年香屑。\n" NOR, me);
    return 1;
}
