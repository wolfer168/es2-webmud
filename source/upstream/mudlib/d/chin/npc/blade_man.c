// /d/chin/npc/blade_man.c — 青邪宮 NPC：刀客（Blade man），L30 哭笑門通道。很一般的路人武者。
// 設計：docs/AREA_CHIN.md（使用者，2026-12-10）。強度比照水嵐縣的劍客，換成單刀。

#include <npc.h>
inherit F_FIGHTER;

void create()
{
    seteuid(getuid());
    set_name("刀客", ({ "blade man", "blade", "man" }));
    set_race("human");
    set_class("fighter");
    set_level(10);
    set("age", 28);
    set("long", @LONG
一個腰間掛著單刀的中年漢子，衣衫舊得發白，臉上帶著趕了遠路的倦色，一雙眼睛卻不住地打量四周，像是在找什麼人。
LONG
    );
    set_skill("unarmed", 20);
    set_skill("dodge", 20);
    set_skill("parry", 20);
    set_skill("blade", 20);
    set_power("C");
    setup();
    carry_object("/obj/area/obj/blade")->wield();   // 單刀
    carry_object("/obj/area/obj/cloth")->wear();    // 布衣
}
