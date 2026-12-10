// /d/chin/npc/beili_chi_han.c — 青邪宮 NPC：百里七寒（Beili-chi han），八穴鬼徑第五關中注房。設計：docs/AREA_CHIN.md、docs/maps/八穴鬼徑與NPC.xlsx（使用者，2026-12-10）。
inherit "/custom/legacy_npc/legacy_npc";

void create()
{
    seteuid(getuid());
    set_name("百里七寒", ({ "beili-chi han", "beili-chi", "han" }));
    set("title", "才丐");
    set_race("human");
    set_class("fighter");
    set_level(60);
    set("gender", "male");
    set("age", 67);
    set("long", "一個衣衫襤褸的老叫化，頭髮亂得像一蓬枯草，指間卻還沾著墨漬，桌上那本字帖正是他閒來臨摹的。別看他一副落魄模樣，兩條腿往地上一站，穩得像生了根一般。\n");
    set_power("S");
    setup();
    carry_object("/custom/armor/feet/iron_boots")->wear();   // 鐵丐靴
    carry_object("/obj/area/obj/cloth")->wear();   // 布衣
}
