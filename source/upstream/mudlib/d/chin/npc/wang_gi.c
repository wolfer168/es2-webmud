// /d/chin/npc/wang_gi.c — 青邪宮 NPC：王機（Wang gi），八穴鬼徑第四關四滿房。設計：docs/AREA_CHIN.md、docs/maps/八穴鬼徑與NPC.xlsx（使用者，2026-12-10）。
inherit "/custom/legacy_npc/legacy_npc";

void create()
{
    seteuid(getuid());
    set_name("王機", ({ "wang gi", "wang", "gi" }));
    set("title", "勾血寨寨主");
    set_race("human");
    set_class("fighter");
    set_level(50);
    set("gender", "male");
    set("age", 50);
    set("long", "一條滿臉橫肉的粗豪大漢，大剌剌地斜倚在虎眼紫鋼花雕椅上，腰間的刀柄被手掌磨得發亮。他是勾血寨的寨主，一開口便是震得人耳朵嗡嗡作響的大嗓門，活脫脫一個山大王。\n");
    set_skill("ksanmando", 150);
    map_skill("blade", "ksanmando");
    map_skill("parry", "ksanmando");
    // 擊殺者獲得戰場功勳。
    set("bounty", ([ "military service": 3750 ]));
    set_power("A");
    setup();
    carry_object("/d/npc/obj/ghosts_blade")->wield();   // 百鬼刀
    carry_object("/custom/armor/waist/girl_girth")->wear();   // 束腰帶
}
