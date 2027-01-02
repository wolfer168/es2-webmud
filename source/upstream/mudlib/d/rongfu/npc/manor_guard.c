// /d/rongfu/npc/manor_guard.c — 榮府 NPC：護院，守在大門口（殺業練功的對象，舊站攻略「榮府：進補好地方」）。
// 區域文件見 docs/AREA_RONGFU.md；設計頁 rongfu/design/index.html（使用者確認，2027-01-02）。

#include <npc.h>
inherit F_FIGHTER;

void create()
{
    seteuid(getuid());
    set_name("護院", ({ "manor guard", "guard" }));
    set_race("human");
    set_class("fighter");
    set_level(25);
    set("gender", "male");
    set("age", 30);
    set("attitude", "peaceful");
    set("long", "一名身材精壯的榮府護院，腰懸單刀，站得筆直，一雙眼睛不住地打量著往來的人。\n");
    set_power("C");
    setup();
    carry_object(STOCK_WEAPON("blade"))->wield();
    carry_object(STOCK_ARMOR("cloth"))->wear();
}
