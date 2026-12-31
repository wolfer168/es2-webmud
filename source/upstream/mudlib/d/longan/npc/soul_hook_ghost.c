// /d/longan/npc/soul_hook_ghost.c — 龍安 NPC：勾魂鬼（舊站人物，妖塔三層主要人物）。人形 NPC，名字帶鬼而已，不是鬼魂（使用者指示，2026-12-30）。舊站有身上的東西；裝備帶原件（使用者指示，2026-12-30）。
// 區域文件見 docs/AREA_LONGAN.md。


#include <npc.h>
inherit F_FIGHTER;

void create()
{
    seteuid(getuid());
    set_name("勾魂鬼", ({ "symbol-ghost of death", "symbol-ghost", "symbol ghost", "ghost" }));
    set_race("human");
    set_class("fighter");
    set_level(55);
    set("gender", "male");
    set("age", 50);
    set("attitude", "aggressive");
    set("long", "一個瘦得只剩一把骨頭的高個兒，一張馬臉白得像糊了一層紙，手裡一條烏黑的長鞭拖在地上。據說被他的鞭梢纏上的人，三魂七魄都要被勾走一半。\n");
    set("tower_guard", 1);   // 守著往上的石梯（d/longan/tower/tower.h）
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "emote 抖了抖手中的長鞭，鞭梢在地上拖出一道細長的痕跡。" :),
        (: command, "say 又來一個 ... 陽壽還沒盡，就急著來報到了？" :),
    }));
    set_power("A");
    set("no_slave", 1);   // 妖塔的主要人物不能被附身帶出塔（使用者指示，2026-12-31）
    setup();
    carry_object("/d/longan/npc/obj/god_whip")->wield("whip");
}
