// /d/pingyang/npc/obj/venison.c — 平陽山小店店小二賣的鹿肉（舊站貨品）。食物 +100，價值 50 文。

inherit COMBINED_ITEM;
inherit F_FOOD;

void create()
{
    set_name("鹿肉", ({ "venison" }));
    if( !clonep() ) {
        set("unit", "些");
        set("base_unit", "塊");
        set("base_value", 50);
        set("value", 50);   // F_VENDOR 直接讀 value
        set("base_weight", 300);
        set("food_stuff", 100);
        set("long", "一塊烤得焦香的鹿肉，是山裡獵戶打來的野味。\n");
    }
    set_amount(1);
    setup();
}
