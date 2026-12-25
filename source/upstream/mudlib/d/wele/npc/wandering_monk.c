// /d/wele/npc/wandering_monk.c — 白象寺 NPC：雲遊僧（新做，使用者確認人物名單，2026-12-24）。
// 雲水寮掛單的外地僧人，偶爾說些各地見聞。
// 區域文件見 docs/AREA_WELE.md。

#include <npc.h>
inherit F_VILLAGER;

void create()
{
    seteuid(getuid());
    set_name("雲遊僧", ({ "wandering monk", "wandering", "monk" }));
    set_race("human");
    set_class("monk");
    set_level(30);
    set("gender", "male");
    set("age", 50);
    set("attitude", "peaceful");
    set("long", "一個風塵僕僕的外地僧人，草鞋磨得快見了底，掛單在寺裡歇腳，說起各地見聞來倒是頭頭是道。\n");
    set("custom_faction", "bonze.wele");
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "say 貧僧從北邊來﹐一路上聽說武威軍營跟平陽山的山賊又對上了。" :),
        (: command, "say 婁縣那邊靠著擘雲大澤﹐濕氣重得很﹐施主若要南下﹐可得多備些衣裳。" :),
        (: command, "emote 揉了揉走得發酸的腳底。" :),
    }));
    set_power("B");
    setup();
    carry_object("/d/wele/npc/obj/monk_robe")->wear();
}
