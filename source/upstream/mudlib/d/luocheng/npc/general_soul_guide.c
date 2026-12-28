// /d/luocheng/npc/general_soul_guide.c — 羅城：引魂鬼將（鬼王散殃麾下四鬼將之一，由 san_yang.c 叫出來）。
// 60 級、S 級、軍人；兵器soul_guide_staff。共用規則見 ghost_general.h、docs/AREA_LUOCHENG.md。

#include "/d/luocheng/npc/ghost_general.h"

void create()
{
    seteuid(getuid());
    set_name("引魂鬼將", ({ "soul-guide general", "general" }));
    set("long", "瘟疫那年守城的兵卒﹐連人帶甲燒在城外的焚屍坑裡﹐魂魄沒能散去﹐被散殃收在麾下。軍衣殘破﹐眼眶裡只剩兩點暗藍的鬼火﹐雙手拄著一根纏滿白麻布的長杖﹐杖頭的銅鈴叮叮噹噹響個不停。\n");
    general_setup();
    setup();
    general_after_setup();
    carry_object("/d/luocheng/npc/obj/soul_guide_staff")->wield("twohanded staff");
}
