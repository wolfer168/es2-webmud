// captain.c — 武威校尉：在校場操練士兵。
#include <npc.h>
#include <ansi.h>

inherit F_SOLDIER;

void create()
{
    seteuid(getuid());
    set_name("武威校尉", ({ "wuwei captain", "captain" }));
    set_race("human");
    set_class("soldier");
    set_level(40);
    set("gender", "male");
    set("age", 34);
    set("long", "武威軍營的校尉，專管校場操練，嗓門洪亮，神情嚴肅。\n");
    set("chat_chance", 4);
    set("chat_msg", ({
        (: command, "say 腰挺直！槍端平！" :),
        (: command, "say 再來一遍，動作要齊！" :),
    }));
    set_power("B");
    setup();
    carry_object("/d/npc/obj/iron_helmet")->wear();
    carry_object("/d/npc/obj/ring_armor")->wear();
    carry_object("/d/npc/obj/clothboot")->wear();
    carry_object("/custom/weapon/pike/war_lance")->wield("twohanded pike");
}

int accept_fight() { return 0; }
