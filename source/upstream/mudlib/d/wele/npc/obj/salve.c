// /d/wele/npc/obj/salve.c — 金創藥（十里長亭的行腳商人販售）。
// 「怒目低眉」任務第二關替白鹿裹傷用（bandage deer，見 npc/white_deer.c）。
inherit COMBINED_ITEM;

void create()
{
    set_name("金創藥", ({ "salve", "medicine" }));
    if( !clonep() ) {
        set("unit", "包");
        set("base_unit", "包");
        set("base_value", 500);
        set("base_weight", 50);
        set("long", "一小包黃褐色的藥粉，用油紙包著，聞起來有股辛辣的草藥味，專治刀傷外傷。\n");
    }
    setup();
}

