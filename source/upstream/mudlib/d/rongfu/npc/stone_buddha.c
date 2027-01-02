// /d/rongfu/npc/stone_buddha.c — 榮府：內院門口的石佛像（練武假人）。
// 舊站：「榮府：內院門口有一個 buddha（石佛像），算是耐打好練，又相對安全的地方」（es2tips〈練功標靶假人〉）。
// 繼承共用假人基底 /feature/npc/dummy（docs/NPC_DUMMY.md）：不還手、不損壞。
// 區域文件見 docs/AREA_RONGFU.md；設計頁 rongfu/design/index.html（使用者確認，2027-01-02）。
#include <ansi.h>
inherit "/feature/npc/dummy";

void create()
{
    set_name("石佛像", ({ "stone buddha", "buddha" }));
    set_race("human");
    set_class("commoner");
    set_level(20);
    set("long", "一尊半人高的石佛像，盤膝而坐，佛面慈和，雙目低垂。身上佈滿深淺不一的拳印掌痕，看來常有人對著它練拳，它也只是默默地承受著。\n");
    setup();
}
