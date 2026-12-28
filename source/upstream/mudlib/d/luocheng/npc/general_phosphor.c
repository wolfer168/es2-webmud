// /d/luocheng/npc/general_phosphor.c — 羅城：燐火鬼將（鬼王散殃麾下四鬼將之一，由 san_yang.c 叫出來）。
// 60 級、S 級、軍人；兵器phosphor_sword。共用規則見 ghost_general.h、docs/AREA_LUOCHENG.md。

#include "/d/luocheng/npc/ghost_general.h"

void create()
{
    seteuid(getuid());
    set_name("燐火鬼將", ({ "phosphor general", "general" }));
    set("long", "瘟疫那年守城的兵卒﹐連人帶甲燒在城外的焚屍坑裡﹐魂魄沒能散去﹐被散殃收在麾下。軍衣殘破﹐眼眶裡只剩兩點暗藍的鬼火﹐背上斜背著一柄骨白色的雙手劍﹐劍身浮著幾點藍綠的燐火。\n");
    general_setup();
    setup();
    general_after_setup();
    carry_object("/d/luocheng/npc/obj/phosphor_sword")->wield("twohanded sword");
}
