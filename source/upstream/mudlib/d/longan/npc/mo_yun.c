// /d/longan/npc/mo_yun.c — 龍安 NPC：摩雲（舊站人物，妖塔四層主要人物）。摩雲山寨主，戰死後陰魂凝成肉身，被江湖術士封進妖塔（es2tips〈摩雲 妖塔…〉）。舊站有身上的東西；裝備帶原件（使用者指示，2026-12-30）。
// 區域文件見 docs/AREA_LONGAN.md。


#include <npc.h>
inherit F_FIGHTER;

void create()
{
    seteuid(getuid());
    set_name("摩雲", ({ "mo yun", "mo", "yun" }));
    set("title", "摩雲山寨主");
    set_race("human");
    set_class("soldier");
    set_level(50);   // 50 級 A 級（使用者同意，2027-01-01）
    set("gender", "male");
    set("age", 50);
    set("attitude", "aggressive");
    set("long", "一個鐵塔般的巨漢，身披一副黑沉沉的鎧甲，外頭罩著一件血跡斑斑的征衣，雙手握著一柄巨斧。他的臉一半是燒焦的疤，一雙眼睛紅得像要滴出血來，當年那場大火燒死了他，卻沒燒盡他的恨。\n");
    set("tower_guard", 1);   // 守著往上的石梯（d/longan/tower/tower.h）
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "emote 把巨斧往地上一拄，殘旗廳裡嗡的一聲迴響。" :),
        (: command, "say 呂翌 ... 天朝的狗 ... 老子的兄弟，一個一個都要討回來！" :),
    }));
    set_power("A");
    set("no_slave", 1);   // 妖塔的主要人物不能被附身帶出塔（使用者指示，2026-12-31）
    setup();
    carry_object("/d/npc/obj/dragon_killer_axe")->wield("twohanded axe");
    carry_object("/d/npc/obj/hell_dragon_armor")->wear();
    carry_object("/d/npc/obj/blood_stained_cloth")->wear();
    carry_object("/custom/zhenwu/obj/fire_gauntlets")->wear();
    carry_object("/d/longan/npc/obj/chaos_pearl");
    carry_money("gold", 5);
}
