// /d/xueshan/npc/traveller.c — 雪嶺村 NPC：旅人（Traveller），在雪山客棧前。
// 舊站 es2tips〈老乞婆…〉記棉襖出自「雪山客棧前 traveller」；穿著棉襖，打倒他就拿得到。
// 設計：專案設計頁 snowmt/design/index.html；區域文件 docs/AREA_XUESHAN.md（使用者定案，2027-01-01）。

#include <npc.h>

inherit F_VILLAGER;

void create()
{
    set_name("旅人", ({ "traveller" }));
    set_race("human");
    set_class("commoner");
    set_level(8);
    set("gender", "male");
    set("age", 32);
    set("long", "一個風塵僕僕的旅人，背著一只鼓鼓的包袱，正跺著腳抖落靴上的積雪，看樣子是翻過山嶺來投宿的。\n");
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "emote 呵了呵凍僵的手，把棉襖的領口又拉緊了些。" :),
        (: command, "say 這鬼天氣，再往上走怕是要凍死人了。" :),
    }));
    set_power("C");
    setup();
    carry_money("silver", 2);
    carry_object(__DIR__"obj/maro")->wear();
}
