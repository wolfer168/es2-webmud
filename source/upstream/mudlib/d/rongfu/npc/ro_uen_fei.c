// /d/rongfu/npc/ro_uen_fei.c — 榮府 NPC：「屠龍虎」駱雲飛（舊站 Luo yun fei），英雄樓的客人。
// 舊站：戴戰帽、拿巨刀（es2_pal 頭盔／刀表）；虎刀門張雲的敘述說他在總壇比武大會苦鬥近百合才落敗。
// 人類、武者 50 級、虎刀門、強度 A；ID 照姓氏表 駱 = ro（使用者定案，2027-01-02）。
// 區域文件見 docs/AREA_RONGFU.md；設計頁 rongfu/design/index.html（使用者確認，2027-01-02）。

#include <npc.h>
inherit F_FIGHTER;

void create()
{
    seteuid(getuid());
    set_name("駱雲飛", ({ "ro uen fei", "ro", "uen fei", "uen", "fei" }));
    set("nickname", "屠龍虎");
    set_race("human");
    set_class("fighter");
    set_level(50);
    set("gender", "male");
    set("age", 40);
    set("attitude", "peaceful");
    set("long", "一條虎背熊腰的大漢，臉上一道舊刀疤從眉角斜拉到嘴邊，笑起來反倒添了幾分豪氣。背上斜負著一把六尺來長的巨刀，刀鞘被磨得油亮。\n");
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "emote 端起酒碗一飲而盡，把碗重重往桌上一擱。" :),
        (: command, "say 再拿酒來！今日不醉不歸。" :),
    }));
    set("custom_faction", "fighter.tiger");   // 虎刀門（docs/CUSTOM_NPC_SKILL.md）
    set_power("A");
    setup();
    carry_object("/d/npc/obj/war_hat")->wear();   // 戰帽
    carry_object("/d/rongfu/npc/obj/colosus_blade")->wield("twohanded blade");   // 巨刀
    carry_object(STOCK_ARMOR("cloth"))->wear();
}
