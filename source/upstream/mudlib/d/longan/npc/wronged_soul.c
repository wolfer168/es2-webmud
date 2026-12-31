// /d/longan/npc/wronged_soul.c — 龍安 NPC：冤魂（舊站人物，妖塔二層主要人物）。人形 NPC，名字帶鬼魂的字而已，不是鬼魂，和到處飄的冤魂小鬼是兩回事（使用者指示，2026-12-30）。舊站有身上的東西；裝備帶原件（使用者指示，2026-12-30）。
// 區域文件見 docs/AREA_LONGAN.md。


#include <npc.h>
inherit F_FIGHTER;

void create()
{
    seteuid(getuid());
    set_name("冤魂", ({ "wronged soul", "soul" }));
    set_race("human");
    set_class("fighter");
    set_level(50);
    set("gender", "male");
    set("age", 38);
    set("attitude", "aggressive");
    set("long", "一個穿著黑獄服的人，手腳上還套著斷了的鐵鍊，臉色青白得不像活人。他守在石梯前，嘴裡翻來覆去唸著一句聽不清的話，看你的眼神像是看著仇人。\n");
    set("tower_guard", 1);   // 守著往上的石梯（d/longan/tower/tower.h）
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "emote 扯了扯手腕上的斷鍊，鐵環叮噹作響。" :),
        (: command, "say 不是我 ... 不是我做的 ... 你們為什麼不信 ..." :),
    }));
    set_power("A");
    set("no_slave", 1);   // 妖塔的主要人物不能被附身帶出塔（使用者指示，2026-12-31）
    setup();
    carry_object("/d/npc/obj/black_suit")->wear();
}
