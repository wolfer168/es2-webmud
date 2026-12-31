// /d/longan/npc/ghost_of_kills.c — 龍安 NPC：食人鬼（舊站人物，妖塔一層主要人物）。人形 NPC，名字帶鬼而已，不是鬼魂（使用者指示，2026-12-30）。舊站有身上的東西；裝備帶原件（使用者指示，2026-12-30）。
// 區域文件見 docs/AREA_LONGAN.md。


#include <npc.h>
inherit F_FIGHTER;

void create()
{
    seteuid(getuid());
    set_name("食人鬼", ({ "ghost of kills", "ghost" }));
    set_race("human");
    set_class("fighter");
    set_level(45);
    set("gender", "male");
    set("age", 45);
    set("attitude", "aggressive");
    set("long", "一個身形佝僂的怪人，披頭散髮，嘴邊一圈乾了的血痂，指甲又黑又長。他蹲在血池邊，手裡一根白骨杖，見了活人，喉嚨裡便咕嚕咕嚕地響。\n");
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "emote 伸出舌頭舔了舔白骨杖的杖頭，咧嘴一笑。" :),
        (: command, "emote 把手伸進血池裡攪了攪，撈起來湊到鼻子前嗅了嗅。" :),
    }));
    set_power("A");
    set("no_slave", 1);   // 妖塔的主要人物不能被附身帶出塔（使用者指示，2026-12-31）
    setup();
    carry_object("/d/npc/obj/bone_staff")->wield("twohanded staff");
}
