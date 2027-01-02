// /d/lingyun/npc/lingyun_disciple.c — 靈雲觀中庭：靈雲觀弟子（兩名）。

#include <npc.h>

inherit F_FIGHTER;

void create()
{
    set_name("靈雲觀弟子", ({ "lingyun disciple", "lingyun", "disciple" }));
    set_race("human");
    set_class("taoist");
    set_level(12);
    set("age", 20 + random(10));
    set("long", "一名年輕的靈雲觀弟子，青衣道袍束得整整齊齊，背上斜插一柄桃木劍，眉宇間帶著幾分修道人的沉靜。\n");
    set_skill("sword", 35);
    set_skill("dodge", 30);
    set_skill("parry", 30);
    set_power("C");
    setup();
    carry_object("/d/npc/obj/green_robe")->wear();
    carry_object("/d/npc/obj/peachwood_sword")->wield();
}
