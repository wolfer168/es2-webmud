// /d/oldpine/entrance.c — 老松林（D4）。房間敘述依設計表提示撰寫。

#include <room.h>
#include <ansi.h>

inherit ROOM;

string look_scrape();

void create()
{
    set("short", "老松林");
    set("long", @LONG
出了雪亭鎮往東南不遠，便是這片綿延數里的老松林。高大的松樹一株挨著一株，枝葉遮天，即使是正午，林子裡也顯得陰暗。這裡原是雪亭鎮往來喬陰的捷徑，近來卻因為土匪出沒，旅人多半寧可繞道五堂鎮。路旁立著一塊被風雨侵蝕的木牌，上頭的字跡已經模糊難辨。往西北可以回到雪亭鎮，往南則有一條小路深入林中。
LONG
    );
    set("exits", ([
        "northwest" : "/d/snow/sgate",
        "south" : __DIR__"clearing_w",
    ]));
    set("map/area", "老松林");
    set("detail/松樹", (: look_scrape :));
    setup();
}

// ------------------------------------------------------------------
// 迷羅香法學法任務（三選二，使用者定案，2026-12-27）：接了無想禪師的任務才找得到香材。
// ------------------------------------------------------------------
#define GATHER_ITEM "/d/oldpine/obj/pine_resin"
#define GATHER_GOT  "bonze_adv/incense_got/resin"

private int can_gather(object me)
{
    return objectp(me) && me->query("bonze_adv/incense_magic") == 1 && !me->query(GATHER_GOT);
}

string look_scrape()
{
    if( can_gather(this_player()) )
        return "松樹的樹皮皸裂﹐裂縫裡凝著一塊塊琥珀色的松脂﹐湊近便聞得到一股清苦的松香﹐可以刮 (scrape) 下一些。\n";
    return "松樹的樹皮皸裂﹐一株挨著一株﹐林子裡滿是松針的氣味。\n";
}

void init()
{
    add_action("do_scrape", "scrape");
}

int do_scrape(string arg)
{
    object me = this_player();

    if( !arg || member_array(arg, ({ "松脂", "松樹", "resin" })) < 0 ) return 0;
    if( !can_gather(me) ) return notify_fail("樹皮上的松脂早就乾硬了﹐刮不下什麼來。\n");
    if( present("pine resin", me) ) return notify_fail("你身上已經有一塊松脂了。\n");
    new(GATHER_ITEM)->move(me);
    message_vision(CYN "$N用指甲沿著樹皮的裂縫﹐小心刮下一塊琥珀色的松脂。\n" NOR, me);
    return 1;
}
