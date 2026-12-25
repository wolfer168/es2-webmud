// /d/pingyang/npc/evil_bandit.c — 平陽山 NPC：平陽山惡匪。舊站名稱（Horror bandit），在上寨、石廳與內府。
// 區域文件見 docs/AREA_PINGYANG.md。

#include <npc.h>
inherit F_FIGHTER;
inherit F_BANDIT;   // 土匪檔：預設主動攻擊，殺死的軍人得到戰場功勳
#include "/d/pingyang/war_npc.h"
#include "/d/pingyang/pozhen.h"

void create()
{
    seteuid(getuid());
    set_name("平陽山惡匪", ({ "horror bandit", "horror", "bandit" }));
    set_race("human");
    set_class("fighter");
    set_level(55);
    set("gender", "male");
    set("age", 38);
    set("long", "一個身形魁梧的惡匪，赤著兩條筋肉虯結的手臂，手中的板斧刃口缺了好幾處，看得出是從死人堆裡殺出來的。\n");
    set_power("A");
    PINGYANG_WAR_BOOST;
    PINGYANG_POZHEN(({ "axe", "twohanded axe" }));
    setup();
    carry_object("/obj/area/obj/broadaxe")->wield();
    carry_object("/d/npc/obj/leather_armor")->wear();
}
