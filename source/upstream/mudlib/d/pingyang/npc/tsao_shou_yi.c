// /d/pingyang/npc/tsao_shou_yi.c — 平陽寨教頭 曹守義（演武場常駐）。
// 原是營中的槍棒教頭，嗓門大、規矩嚴。用點鋼槍。不主動攻擊。

#include <npc.h>
inherit F_FIGHTER;
inherit F_BANDIT;   // 土匪檔：殺死的軍人得到戰場功勳（不主動攻擊，見下方 attitude）
#include "/d/pingyang/war_npc.h"
#include "/d/pingyang/pozhen.h"

void create()
{
    seteuid(getuid());
    set_name("曹守義", ({ "tsao shou-yi", "tsao", "shou-yi", "shou", "yi", "shou yi" }));
    set("title", "平陽寨教頭");
    set_race("human");
    set_class("soldier");
    set_level(65);
    set("gender", "male");
    set("age", 45);
    set("attitude", "peaceful");
    set("long", "曹守義生得膀大腰圓，一副嗓門震得演武場邊的木樁嗡嗡作響。他原是營中的槍棒教頭，寨裡的嘍囉見了他又怕又服，練槍時沒有一個敢偷懶。\n");
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "say 槍要端平！手抖成這樣，上了陣是給人家送腦袋去的嗎？" :),
        (: command, "emote 一把奪過嘍囉手裡的長槍，抖手刺出，槍尖正點在木樁的舊痕上。" :),
    }));
    set_power("A");
    PINGYANG_WAR_BOOST;
    PINGYANG_POZHEN(({ "pike", "twohanded pike" }));
    setup();
    carry_object("/d/pingyang/npc/obj/war_coat")->wear();
    carry_object("/d/pingyang/npc/obj/steel_pike")->wield("twohanded pike");
}
