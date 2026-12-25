// /d/wele/npc/chanting_monk.c — 白象寺 NPC：誦經僧（新做，使用者確認人物名單，2026-12-24）。
// 大雄寶殿佛前誦經的僧人（安全區）。
// 區域文件見 docs/AREA_WELE.md。

#include <npc.h>
inherit F_VILLAGER;

void create()
{
    seteuid(getuid());
    set_name("誦經僧", ({ "chanting monk", "chanting", "monk" }));
    set_race("human");
    set_class("monk");
    set_level(15);
    set("gender", "male");
    set("age", 35);
    set("attitude", "peaceful");
    set("long", "一個盤膝坐在蒲團上的僧人，手敲木魚，口誦經文，對身旁來往的香客恍若不聞。\n");
    set("custom_faction", "bonze.wele");
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "emote 輕敲木魚﹐低聲誦經。" :),
    }));
    set_power("C");
    setup();
    carry_object("/d/wele/npc/obj/monk_robe")->wear();
}
