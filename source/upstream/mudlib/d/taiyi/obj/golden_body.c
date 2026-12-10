// /d/taiyi/obj/golden_body.c — 太乙金身：太乙觀開山祖師留下的金身，供在前庭（N74）讓信眾膜拜。
// 比照七彩石（/d/snow/obj/stone.c）做成搬不動的擺設；設計見 docs/AREA_TAIYI.md（使用者定案，2026-12-10）。

#include <ansi.h>

inherit ITEM;

void create()
{
    set_name(HIY "太乙金身" NOR, ({ "golden body", "body" }));
    set_weight(100000000);
    set("no_get", 1);
    if( !clonep() ) {
        set("unit", "尊");
        set("value", 1);
        set("long",
            "一尊盤膝端坐的金身，通體貼著金箔，在香火映照下隱隱生光。這是太乙觀\n"
            "開山祖師坐化後留下的肉身，祖師眉目低垂，神情安詳，彷彿仍在靜靜參悟\n"
            "大道。觀中弟子世代供奉，來往的信眾也總要在金身前跪下膜拜 (kneel)，\n"
            "祈求祖師庇佑。\n");
    }
    setup();
}

void init()
{
    add_action("do_kneel", "kneel");
}

int do_kneel(string arg)
{
    object me = this_player();

    if( !arg || member_array(arg, ({ "golden body", "body", "金身", "太乙金身" })) < 0 )
        return 0;
    if( me->is_busy() || me->is_fighting() )
        return notify_fail("你現在沒有辦法這麼做。\n");
    message_vision("$N整了整衣冠，在太乙金身前雙膝跪倒，恭恭敬敬地拜了三拜。\n", me);
    tell_object(me, "金身低垂的雙目彷彿正望著你，一股說不出的寧靜湧上心頭，連日來的塵勞似乎都輕了幾分。\n");
    return 1;
}
