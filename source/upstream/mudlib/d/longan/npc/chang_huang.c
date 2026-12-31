// /d/longan/npc/chang_huang.c — 龍安 NPC：張黃（舊站人物，妖塔六層主要人物）。當年築塔的術士頭目，撬下鎮塔的九天玄石帶在身上（劇情見 docs/AREA_LONGAN.md）。舊站有身上的東西；裝備帶原件（使用者指示，2026-12-30）。
// 區域文件見 docs/AREA_LONGAN.md。


#include <npc.h>
inherit F_FIGHTER;

void create()
{
    seteuid(getuid());
    set_name("張黃", ({ "chang huang", "chang", "huang" }));
    set_race("human");
    set_class("fighter");
    set_level(50);   // 50 級 A 級（使用者指示，2026-12-31）
    set("gender", "male");
    set("age", 60);
    set("attitude", "aggressive");
    set("long", "一個乾瘦的老者，穿一身褪了色的黃袍，腰上繫著一條綴滿骷髏小牌的腰束，手裡提著一柄流星槌。他站在陣台旁，枯瘦的手掌按在一塊微微發光的黑石上，臉上的笑容讓人渾身發冷。\n");
    set("tower_guard", 1);   // 守著往上的石梯（d/longan/tower/tower.h）
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "emote 撫摸著手裡那塊黑石，嘴裡唸唸有詞。" :),
        (: command, "say 這塔是老夫蓋的，塔裡的東西，自然都是老夫的。" :),
        (: command, "emote 側耳聽了聽樓上的動靜，嘿嘿地笑了。" :),
    }));
    set_skill("quake hammer", 200);   // 撼山鎚法（使用者指示，2026-12-31）；手寫的技能不會被強度蓋掉
    map_skill("twohanded blunt", "quake hammer");
    set_power("A");
    set("no_slave", 1);   // 妖塔的主要人物不能被附身帶出塔（使用者指示，2026-12-31）
    setup();
    carry_object("/d/npc/obj/whirlwind_blunt")->wield("twohanded blunt");
    carry_object("/d/npc/obj/black_gauntlets")->wear();
    carry_object("/d/npc/obj/ghosts_girdle")->wear();
    carry_object("/d/longan/npc/obj/jiutian_stone");
}
