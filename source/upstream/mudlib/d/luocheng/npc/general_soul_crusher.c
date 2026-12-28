// /d/luocheng/npc/general_soul_crusher.c — 羅城：碎魄鬼將（鬼王散殃麾下四鬼將之一，由 san_yang.c 叫出來）。
// 60 級、S 級、軍人；兵器soul_crusher_hammer。共用規則見 ghost_general.h、docs/AREA_LUOCHENG.md。

#include "/d/luocheng/npc/ghost_general.h"

void create()
{
    seteuid(getuid());
    set_name("碎魄鬼將", ({ "soul-crusher general", "general" }));
    set("long", "瘟疫那年守城的兵卒﹐連人帶甲燒在城外的焚屍坑裡﹐魂魄沒能散去﹐被散殃收在麾下。軍衣殘破﹐眼眶裡只剩兩點暗藍的鬼火﹐肩上扛著一柄比人還沉的黑鐵巨鎚﹐每走一步地面都跟著一震。\n");
    general_setup();
    set_attr("str", 50);   // 膂力不到 45 提不起碎魄鎚
    setup();
    general_after_setup();
    carry_object("/d/luocheng/npc/obj/soul_crusher_hammer")->wield("twohanded blunt");
}
