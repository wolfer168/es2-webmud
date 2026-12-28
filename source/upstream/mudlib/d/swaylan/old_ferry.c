// /d/swaylan/old_ferry.c — 水嵐縣（W10）。房間敘述依設計表需求撰寫。

#include <room.h>
#include <ansi.h>

inherit ROOM;

string look_pull();

void create()
{
    set("short", "舊渡口");
    set("long", @LONG
這裡原是水嵐縣的渡口，自從河道淤積，船家都搬去了新渡口，碼頭便荒廢下來。半截石階斜斜伸進淤泥裡，長滿了蘆葦，四周的圍牆坍出好幾處破洞，只剩幾隻水鳥在泥灘上踱來踱去。
LONG
    );
    set("exits", ([
        "south" : __DIR__"dirt_road",
    ]));
    set("no_fight", 1);   // 渡口一律非戰區（使用者指示，2026-10-30）
    set("objects", ([
        "/d/npc/ghost/kosamebou" : 1,
    ]));
    set("map/area", "水嵐縣");
    set("detail/泥灘", (: look_pull :));
    setup();
}

// ------------------------------------------------------------------
// 迷羅香法學法任務（三選二，使用者定案，2026-12-27）：接了無想禪師的任務才找得到香材。
// ------------------------------------------------------------------
#define GATHER_ITEM "/d/swaylan/obj/calamus_root"
#define GATHER_GOT  "bonze_adv/incense_got/calamus"

private int can_gather(object me)
{
    return objectp(me) && me->query("bonze_adv/incense_magic") == 1 && !me->query(GATHER_GOT);
}

string look_pull()
{
    if( can_gather(this_player()) )
        return "泥灘上長著一叢叢菖蒲﹐葉子筆直地挺著﹐根莖埋在淤泥裡﹐可以拔 (pull) 起來。\n";
    return "泥灘上滿是水鳥的爪印﹐一腳踩下去便陷到腳踝。\n";
}

void init()
{
    add_action("do_pull", "pull");
}

int do_pull(string arg)
{
    object me = this_player();

    if( !arg || member_array(arg, ({ "菖蒲", "菖蒲根", "泥灘", "root" })) < 0 ) return 0;
    if( !can_gather(me) ) return notify_fail("泥灘裡的蘆葦根盤根錯節﹐你拔了半天也拔不出什麼。\n");
    if( present("calamus root", me) ) return notify_fail("你身上已經有一截菖蒲根了。\n");
    new(GATHER_ITEM)->move(me);
    message_vision(CYN "$N踩進泥灘﹐攥住一叢菖蒲連根拔起﹐甩了甩上頭的河泥。\n" NOR, me);
    return 1;
}
