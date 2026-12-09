// /d/chin/obj/sunwolf_herb.c — 太陽狼草：後院（V14）的野生草藥，藥性極烈，生吞傷身。
// 吃下去：食物 -200、飲水歸 0（使用者指示，2026-12-09）。

inherit ITEM;
inherit F_FOOD;

void create()
{
    set_name("太陽狼草", ({ "sunwolf herb", "herb", "grass" }));
    set_weight(100);
    if( !clonep() ) {
        set("unit", "株");
        set("value", 300);
        set("long", "一株葉緣帶刺的暗紅色野草，莖上滲著黏稠的汁液，聞起來又苦又辣。據說這種草藥性極烈，炮製得宜能入藥，生吞下肚卻會劇烈翻攪腸胃，輕則上吐下瀉、渴得喉嚨冒火，重則昏厥不醒。\n");
    }
    setup();
}

int stuff_ob(object me)
{
    message_vision("$N把一株太陽狼草塞進嘴裡，囫圇嚼了幾口便硬吞了下去。\n", me);
    tell_object(me, "一股辛辣至極的苦味轟然炸開，彷彿吞下了一團烈火，火燒似的灼痛從喉嚨一路燒進腹中，胃腸痙攣翻攪，你彎下腰大口乾嘔，吐得連酸水都不剩，嘴裡乾得像塞了一把沙。\n");
    tell_room(environment(me), me->name() + "臉色漲得通紅，彎下腰痛苦地乾嘔起來，額頭上冷汗直冒。\n", ({ me }));
    me->consume_stat("food", 200);
    me->consume_stat("water", me->query_stat("water"));
    destruct(this_object());
    return 1;
}
