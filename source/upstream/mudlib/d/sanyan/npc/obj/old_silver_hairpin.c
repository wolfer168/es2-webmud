// /d/sanyan/npc/obj/old_silver_hairpin.c — 舊銀髮簪（es2tips〈旱魃簪 濁魚珠〉）。
// 李璐雯上馬時掉下（一半機率）；交給黑衣老人換濁魚珠、交給余天山換旱魃簪。
#include <ansi.h>
#include <armor.h>

inherit F_HEAD_EQ;

void create()
{
    set_name("舊銀髮簪", ({ "old silver hairpin", "old", "silver", "hairpin" }));
    set_weight(100);
    setup_head_eq();

    if( !clonep() ) {
        set("unit", "支");
        set("value", 3800);
        set("long",
            "一支看起來很舊，但是卻清理得十分乾淨的銀製髮簪，想來對李\n"
            "璐雯來說是非常重要的東西。是拿給她的父親好呢，還是拿給她\n"
            "情郎的父親好呢？\n");
        set("wear_as", "head_eq");
        set("apply_armor/head_eq", ([
            "spi": 1,
        ]));
    }
    set("sanyan_hairpin", 1);
    setup();
}
