// /d/chin/npc/obj/gone_pill.c — 苦退丹（Gone pill），潘焦（N32 小庫房）販售。
// 吃下後：精受傷扣掉的上限恢復 30、氣恢復 50（不超過原本的上限）；食物 +5、飲水 -30（比照武魁龍轉）。
// 設計：docs/AREA_CHIN.md、docs/maps/八穴鬼徑與NPC.xlsx（使用者，2026-12-10）。
// 可堆疊（COMBINED_ITEM），同一種苦退丹放在身上或地上會合成一堆（使用者指示，2026-12-12）。

inherit COMBINED_ITEM;

void create()
{
    set_name("苦退丹", ({ "gone pill", "pill" }));
    if( !clonep() ) {
        set("unit", "些");
        set("base_unit", "顆");
        set("base_value", 5000);
        set("value", 5000);   // F_VENDOR 直接讀 value
        set("base_weight", 5);
        set("long", "一顆黃褐色的小藥丸，聞起來苦得教人皺眉，專治內外傷損。\n");
    }
    set_amount(1);
    setup();
}

int stuff_ob(object me)
{
    message_vision("$N把苦退丹丟進嘴裡，苦得整張臉都皺成一團，好半晌才嚥了下去。\n", me);
    me->supplement_stat("food", 5);
    me->consume_stat("water", 30);
    me->heal_stat("gin", 30);
    me->heal_stat("kee", 50);
    add_amount(-1);
    return 1;
}
