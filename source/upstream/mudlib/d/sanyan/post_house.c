// /d/sanyan/post_house.c — 三煙谷：廢棄驛館。敘述：舊站原文（「但是」刪「是」防標點凸出）。李璐雯出現的條件見 init()。
// 設計：專案設計頁 sanyan/design/index.html（使用者確認，2027-01-02）；區域文件 docs/AREA_SANYAN.md。

#include <room.h>
#include <ansi.h>

inherit ROOM;

#define LADY "/d/sanyan/npc/lee_lu_wen"

// 星光指環（岩心）任務：身上帶著岩心、又走到最後一步（sanyan_star/step 13）或拿著老和尚給的岩心的人
// 走進來，過 1 tick 李璐雯牽著黑馬走進來（舊站原句）。同時只會有一個李璐雯。
int want_lady(object me)
{
    object ob;

    if( !userp(me) ) return 0;
    foreach( ob in all_inventory(me) )
        if( ob->query("sanyan_rock_core") && (ob->query("bonze_core") || me->query("sanyan_star/step") == 13) )
            return 1;
    return 0;
}

void lady_arrive(object me)
{
    object lady;

    if( !objectp(me) || environment(me) != this_object() || present("lee lu wen", this_object()) ) return;
    lady = new(LADY);
    lady->move(this_object());
    tell_room(this_object(), CYN "一個美艷的黑衣女子牽著一匹黑馬走了進來。\n" NOR);
    lady->arrive(me);
}

void init()
{
    ::init();
    if( want_lady(this_player()) && !present("lee lu wen", this_object()) && find_call_out("lady_arrive") < 0 )
        call_out("lady_arrive", 2, this_player());
}

void create()
{
    set("short", "廢棄驛館");
    set("long", @LONG
你現在正站在一間廢棄驛館的斷垣殘壁之中，這間驛館東面的牆壁幾乎已經全塌了，南面原是窗戶，但如今只剩下幾塊斷壁磚塊，地上到處都是大火燒過的痕跡，想必是火災之後便一直廢棄至今，北邊的地板上幾塊地磚給人翻了起來，留下一個淺淺的土坑。
LONG
    );
    set("exits", ([
        "out" : "/d/sanyan/post_front",
        "east" : "/d/sanyan/post_yard",
    ]));
    set("detail/土坑", "幾塊地磚被翻到一旁﹐底下的土坑淺淺的﹐坑邊的土還是鬆的﹐像是有人挖到一半就走了。");
    set("map/area", "三煙谷");
    setup();
}
