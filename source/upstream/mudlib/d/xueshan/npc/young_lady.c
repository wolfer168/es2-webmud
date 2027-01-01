// /d/xueshan/npc/young_lady.c — 雪山 NPC：素衣女子（Young lady），在雪山山頂。
// 舊站 es2tips〈小屋 雪山 雪嶺〉、es2_pal〈ES2-Quest〉記她在雪山山頂，帶著冷玉寶劍；
// 她稱楊子陵「楊師兄」，算冷梅莊弟子。舊站對話屬星光指環任務，等三煙谷一起做（使用者，2027-01-01）。
// 設計：專案設計頁 snowmt/design/index.html；區域文件 docs/AREA_XUESHAN.md。

#include <npc.h>

inherit F_FIGHTER;

void create()
{
    seteuid(getuid());
    set_name("素衣女子", ({ "young lady", "young", "lady" }));
    set_race("human");
    set_class("fighter");
    set_level(30);
    set("gender", "female");
    set("age", 22);
    set("long", "一個身穿素白衣裳的年輕女子，腰間懸著一柄白玉長劍，獨自立在山頂的風雪裡，衣袂被吹得獵獵作響，神色卻十分安靜。\n");
    set("chat_chance", 2);
    set("chat_msg", ({
        (: command, "emote 朝東邊的莽林望了一眼，又低頭拂去劍鞘上的積雪。" :),
    }));
    set("custom_faction", "fighter.lunmay");   // 冷梅莊（docs/martial_arts/門派武功對照表.md）
    set_skill("sword", 100);
    set_skill("dodge", 100);
    set_skill("parry", 100);
    set_power("B");
    setup();
    carry_object(__DIR__"obj/jade_sword")->wield();   // 冷玉寶劍
}
