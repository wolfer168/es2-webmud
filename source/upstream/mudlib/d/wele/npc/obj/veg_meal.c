// /d/wele/npc/obj/veg_meal.c — 素齋（香積廚的火工僧販售）。
inherit COMBINED_ITEM;
inherit F_FOOD;

void create()
{
    set_name("素齋", ({ "vegetarian meal", "meal" }));
    if( !clonep() ) {
        set("unit", "份");
        set("base_unit", "份");
        set("base_value", 30);
        set("base_weight", 300);
        set("food_stuff", 150);
        set("long", "一碗白米飯，配著豆腐、青菜和幾片香菇，清淡爽口。\n");
    }
    setup();
}
