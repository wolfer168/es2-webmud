// /d/chin/obj/saffron.c — 藏紅花（Saffron）：後院（J14）雜草叢裡長的花，可以吃，可堆疊。
// 吃下去：食物 +20；精、氣、神各回復 10～15（使用者指示，2026-12-10）。一朵價值 20 兩銀子。

inherit COMBINED_ITEM;
inherit F_FOOD;

void create()
{
    set_name("藏紅花", ({ "saffron flower", "flower" }));
    if( !clonep() ) {
        set("unit", "些");
        set("base_unit", "朵");
        set("base_weight", 20);
        set("base_value", 2000);
        set("long", "一朵從雜草叢裡冒出頭的花，花瓣細長，紅得像剛沁出的血，花心垂著幾絲鮮豔的橘紅花蕊，湊近一聞，帶著淡淡的甜香與一絲藥味。據說這花蕊既能入菜添色，也能活血安神。\n");
    }
    set_amount(1);
    setup();
}

int stuff_ob(object me)
{
    if( me->query_stat("food") + 20 > me->query_stat_maximum("food") )
        return notify_fail("你的肚子已經裝不下這朵藏紅花了。\n");
    message_vision("$N摘下一朵藏紅花塞進嘴裡，細細嚼了幾口嚥了下去。\n", me);
    me->supplement_stat("food", 20);
    me->supplement_stat("gin", 10 + random(6));
    me->supplement_stat("kee", 10 + random(6));
    me->supplement_stat("sen", 10 + random(6));
    tell_object(me, "一股淡淡的甜香在舌尖化開，隨即化成一縷暖意散向四肢，你覺得精神清爽了不少。\n");
    add_amount(-1);
    return 1;
}
