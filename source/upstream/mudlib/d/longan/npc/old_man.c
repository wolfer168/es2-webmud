// /d/longan/npc/old_man.c — 龍安 NPC：老漢（舊站人物，愛喝酒的無腸老人）。雨花劍法之後另外設計。
// 區域文件見 docs/AREA_LONGAN.md。


#include <npc.h>
inherit F_FIGHTER;

void create()
{
    seteuid(getuid());
    set_name("老漢", ({ "old man", "man" }));
    set_race("human");
    set_class("fighter");
    set_level(50);
    set("gender", "male");
    set("age", 68);
    set("attitude", "peaceful");
    set("long", "一個乾瘦的老頭，蹲在土屋門口曬太陽，一身酒氣隔老遠就聞得到。看他走路搖搖晃晃，一雙眼睛卻清亮得很，手指又長又穩。\n");
    set("no_slave", 1);   // 任務人物，茅山通靈之術附不上（CLAUDE.md）
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "emote 搖了搖手裡的空酒葫蘆，咂了咂嘴。" :),
        (: command, "say 好酒難求啊 ... 這鎮上的酒，淡得跟水一樣。" :),
        (: command, "emote 拿一根竹枝在地上比劃了幾下，又隨手扔了。" :),
    }));
    set_power("A");
    setup();
}
