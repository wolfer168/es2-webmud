// /d/chin/npc/fool_girl.c — 青邪宮 NPC：「傻姑」阿畋（Fool girl），J12 枯井底。設計：docs/AREA_CHIN.md、docs/maps/八穴鬼徑與NPC.xlsx（使用者，2026-12-10）。
#include <npc.h>
inherit F_VILLAGER;

void create()
{
    seteuid(getuid());
    set_name("阿畋", ({ "fool girl", "fool", "girl" }));
    set("nickname", "傻姑");
    set_race("human");
    set_class("commoner");
    set_level(5);
    set("gender", "female");
    set("age", 5);
    set("long", "一個生得眉清目秀的小姑娘，一雙眼睛看上去頗為精明，神情卻帶著幾分癡呆，嘴裡不時念念有詞，也不知是真傻還是裝傻。看她動不動就縮起肩膀發抖的模樣，想來曾經受過莫大的驚嚇。\n");
    set_power("B");
    setup();
}
