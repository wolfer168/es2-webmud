// /d/clan/npc/combat_stake.c — 戰魁（東、西木樁林各兩具）。設計見 docs/CLAN_HALL.md（使用者指示，2026-12-07）。
// 繼承 /feature/npc/dummy：不還手、不閃避、不格擋、不損壞，偷襲必定成功。
inherit "/feature/npc/dummy";

void create()
{
    set_name("戰魁", ({ "combat stake", "combat", "stake" }));
    set_race("human");
    set_class("commoner");
    set_level(20);
    set("long", "一具用鐵木削成的人形假人﹐身上纏著浸過桐油的粗麻﹐關節處嵌著銅箍﹐任憑拳腳刀劍招呼﹐始終紋風不動。\n");
    setup();
}
