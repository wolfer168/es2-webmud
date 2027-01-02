// /d/taiyi/obj/golden_body.c — 太乙金身：太乙觀開山祖師留下的金身，供在前庭（N74）讓信眾膜拜。
// 比照七彩石（/d/snow/obj/stone.c）做成搬不動的擺設；設計見 docs/AREA_TAIYI.md（使用者定案，2026-12-10）。
// 天師四破雙修：天師派道士向金身祈願（pray），隨機領悟本門以外三破之一（使用者定案，2027-01-02）；
// 設計見 docs/martial_arts/天師道法_四破雙修.md。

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
            "祈求 (pray) 祖師庇佑。\n");
    }
    setup();
}

#define SECOND_SCHOOL   "taoism_dual/skill"     // 祈願得到的第二系咒術（永久，一人只有一次）
#define DUAL_LEVEL      30
#define DUAL_MERIT      3000                    // 青邪戰勳（score/chin_war，青邪戰事給分）

// 四派門派記號與本門咒術
mapping school_of = ([
    "taoist.fire"    : "taoism-fire",
    "taoist.freeze"  : "taoism-freeze",
    "taoist.storm"   : "taoism-storm",
    "taoist.thunder" : "taoism-thunder",
]);

void init()
{
    add_action("do_kneel", "kneel");
    add_action("do_pray", "pray");
}

int is_me(string arg)
{
    return arg && member_array(arg, ({ "golden body", "body", "金身", "太乙金身" })) >= 0;
}

/* 技能練到自己的天賦上限。 */
int at_cap(object me, string sk)
{
    return me->query_skill(sk, 1) > 0 && me->query_skill(sk, 1) >= me->restored_skill_cap(sk);
}

int do_pray(string arg)
{
    object me = this_player();
    string own, sk, *pool;

    if( !is_me(arg) ) return 0;
    if( me->is_busy() || me->is_fighting() )
        return notify_fail("你現在沒有辦法這麼做。\n");

    message_vision(CYN "$N在太乙金身前盤膝坐下，閉目凝神，默默祝禱。\n" NOR, me);
    me->start_busy(1);

    own = school_of[me->query("custom_faction")];
    if( !userp(me) || !own ) {
        tell_object(me, CYN "金身依舊低眉垂目，你心頭一片寧靜，此外再無所得。\n" NOR);
        return 1;
    }
    if( me->query(SECOND_SCHOOL) ) {
        tell_object(me, CYN "祖師的心意你已領受過了，金身低眉垂目，再無回應。\n" NOR);
        return 1;
    }
    if( me->query_level() < DUAL_LEVEL || me->query_score("chin_war") < DUAL_MERIT
    ||  !at_cap(me, "spells") || !at_cap(me, "force")
    ||  !at_cap(me, own) ) {
        tell_object(me, CYN "你默禱良久，只覺心念紛雜，始終觸不到祖師的心意，看來是火候未到。\n" NOR);
        return 1;
    }

    pool = ({});
    foreach(sk in values(school_of))
        if( sk != own && me->query_skill(sk, 1) <= 0 ) pool += ({ sk });
    if( !sizeof(pool) ) {
        tell_object(me, CYN "金身低眉垂目，你心中一片澄明，卻再沒有新的領悟。\n" NOR);
        return 1;
    }

    sk = pool[random(sizeof(pool))];
    me->set(SECOND_SCHOOL, sk);
    tell_object(me, CYN "恍惚間金身的雙目似乎睜開了一線，一縷清光直透你的眉心。\n" NOR);
    tell_object(me, CYN "你心中豁然開朗，" + to_chinese(sk) + "的法訣一句句浮上心頭。\n" NOR);
    me->improve_skill_exact(sk, me->skill_threshold(sk, 1) - me->query_learn(sk),
        me->skill_threshold(sk, 1));
    return 1;
}

int do_kneel(string arg)
{
    object me = this_player();

    if( !is_me(arg) ) return 0;
    if( me->is_busy() || me->is_fighting() )
        return notify_fail("你現在沒有辦法這麼做。\n");
    message_vision("$N整了整衣冠，在太乙金身前雙膝跪倒，恭恭敬敬地拜了三拜。\n", me);
    tell_object(me, "金身低垂的雙目彷彿正望著你，一股說不出的寧靜湧上心頭，連日來的塵勞似乎都輕了幾分。\n");
    return 1;
}
