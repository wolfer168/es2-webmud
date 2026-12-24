// /d/wele/npc/novice.c — 白象寺 NPC：小沙彌（新做，使用者確認人物名單，2026-12-24）。
// 庭院角落挑水的小沙彌（舊站敘述說武僧修行初期每天都要從這口井挑水）。
// 區域文件見 docs/AREA_WELE.md。

#include <npc.h>
inherit F_VILLAGER;

void create()
{
    seteuid(getuid());
    set_name("小沙彌", ({ "novice", "monk" }));
    set_race("human");
    set_class("monk");
    set_level(5);
    set("gender", "male");
    set("age", 12);
    set("attitude", "peaceful");
    set("long", "一個剃了光頭的小沙彌，挑著兩只比他身子還大的水桶，走起路來搖搖晃晃，桶裡的水卻一滴也沒灑出來。\n");
    set("custom_faction", "bonze.wele");
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "say 師兄說挑滿一百擔水﹐才肯教我拳腳﹐今天才挑了三十七擔……" :),
        (: command, "emote 把水桶擱在井邊﹐甩了甩發酸的胳膊。" :),
    }));
    set_power("C");
    setup();
    carry_object("/d/wele/npc/obj/monk_robe")->wear();
}
