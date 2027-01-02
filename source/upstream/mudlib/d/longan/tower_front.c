// /d/longan/tower_front.c — 龍安：妖塔外。敘述：新寫（docs/AREA_LONGAN.md，2026-12-30 使用者確認）。
// 區域文件見 docs/AREA_LONGAN.md。

#include <room.h>
#include <ansi.h>

inherit ROOM;

// 進塔要推門旁的石雕龍頭（舊站走法 push 龍頭，使用者指示，2027-01-01）；塔門沒有一般出口，
// 鎮上遊蕩的鬼魂與 NPC 自然進不去。
int do_push(string arg)
{
    object me = this_player();

    if( arg != "龍頭" ) return 0;
    if( me->is_busy() || me->is_fighting() ) return notify_fail("你現在沒有辦法這麼做。\n");
    tell_object(me, CYN "你按住龍頭使勁一推﹐龍口裡喀喀作響﹐塔門向內滑開一道縫﹐你側身擠了進去。\n" NOR);
    message("vision", me->name() + "按住塔門旁的龍頭一推﹐塔門滑開一道縫﹐" + me->name() + "側身擠了進去。\n", this_object(), me);
    if( !me->move(__DIR__"tower/f1_bone_passage") ) return 1;
    message("vision", "塔門喀的一聲滑開一道縫﹐" + me->name() + "側身擠了進來。\n", environment(me), me);
    return 1;
}

void init()
{
    ::init();
    add_action("do_push", "push");
}

void create()
{
    set("short", "妖塔外");
    set("long", @LONG
一座七層石塔孤零零地立在荒坡上，塔身黑得發亮，像被煙燻過，又像浸過什麼東西。四周寸草不生，泥地是暗紅色的，踩上去黏黏的不肯放鞋底。塔門緊閉，門楣上貼滿層層疊疊的黃符，最底下那幾張早已褪成了血色；門旁的石壁上嵌著一顆石雕的龍頭，龍口大張。
LONG
    );
    set("exits", ([
        "west" : __DIR__"villa_gate",
    ]));
    set("objects", ([
        __DIR__"npc/tower_bonze" : 4,
    ]));
    set("detail/龍頭", "一顆石雕的龍頭，雕得猙獰，龍口裡黑洞洞的，兩顆眼珠子卻被人摸得發亮，看來推 (push) 得動。");
    set("detail/塔門", "塔門是整塊的黑石，緊緊閉著，推也推不開；門旁那顆石雕龍頭倒像是個機關。");
    set("map/area", "龍安鎮");
    setup();
}

