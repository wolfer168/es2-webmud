// /d/shuiyue/npc/obj/skull_helmet.c — 獸骨盔（舊站頭盔）：水月村余天山用雍和首與九轉異龍珠做的（d/shuiyue/npc/yu_tian_shan.c）。
// 由 custom/armor/head/ 搬來（2026-12-30，雍和任務）。數值照 es2tips 2013 年的實拿畫面
// （火焰、冰寒傷害防禦力各 100、防禦力 45、悟性 +2；使用者定案，2026-12-30），不用 es2_pal 那份（風擊、冰寒 50、防禦 30）。
#include <ansi.h>
#include <armor.h>

inherit F_HEAD_EQ;

void create()
{
    set_name("\x1b[1;37m獸骨盔\x1b[m", ({ "skull helmet", "helmet" }));
    set_weight(800);
    setup_head_eq();

    if( !clonep() ) {
        set("unit", "頂");
        set("value", 50000);
        set("long",
            "一頂用雍和頭骨做成的頭盔，上面還鑲著一枚黑色的龍珠。\n");
        set("wear_as", "head_eq");
        set("apply_armor/head_eq", ([
            "armor_vs_fire": 100,
            "armor_vs_ice": 100,
            "armor": 45,
            "int": 2,
        ]));
    }
    setup();
}
