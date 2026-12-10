// /d/chin/npc/blindman.c — 青邪宮 NPC：盲眼漢子（Blindman），T24 賓客室側房。設計：docs/AREA_CHIN.md、docs/maps/八穴鬼徑與NPC.xlsx（使用者，2026-12-10）。
inherit "/custom/legacy_npc/legacy_npc";

void create()
{
    seteuid(getuid());
    set_name("盲眼漢子", ({ "blindman", "man" }));
    set_race("human");
    set_class("fighter");
    set_level(15);
    set("gender", "male");
    set("age", 35);
    set("long", "一個雙眼蒙著黑布的精壯漢子，是前來參加盛會的滄盲派弟子，左右手各握一柄匕首，側著耳朵留意四周的動靜。說來奇怪，同門的長老始終不見人影，他的臉上也隱隱透著幾分不安。\n");
    set_power("B");
    setup();
    carry_object("/obj/area/obj/dagger")->wield();   // 匕首（右手，產生時隨機擲字首）
    carry_object("/obj/area/obj/dagger")->wield("secondhand dagger");   // 匕首（左手）
}
