// /d/wele/npc/pilgrim.c — 白象寺 NPC：進香客（新做，使用者確認人物名單，2026-12-24）。
// 往白象寺進香的百姓（兆隱官道、青石小徑各一位）。
// 區域文件見 docs/AREA_WELE.md。

#include <npc.h>
inherit F_VILLAGER;

void create()
{
    seteuid(getuid());
    set_name("進香客", ({ "pilgrim" }));
    set_race("human");
    set_class("commoner");
    set_level(5);
    set("gender", "male");
    set("age", 50);
    set("attitude", "peaceful");
    set("long", "一個上白象寺進香的百姓，手裡捧著香燭，衣裳雖舊卻洗得乾乾淨淨，走得滿頭大汗也不肯歇一歇。\n");
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "say 白象寺的菩薩靈驗得很﹐俺家小子的病就是在這兒求好的。" :),
        (: command, "emote 雙手捧著香燭﹐嘴裡唸唸有詞。" :),
    }));
    set_power("C");
    setup();
    carry_object("/d/npc/obj/coarse_cloth")->wear();
}
