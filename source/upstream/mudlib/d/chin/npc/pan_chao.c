// /d/chin/npc/pan_chao.c — 青邪宮 NPC：潘焦（Pan chao），N32 小庫房，賣各種稀奇古怪的商品。
// 設計：docs/AREA_CHIN.md、docs/maps/八穴鬼徑與NPC.xlsx（使用者，2026-12-10）。

#include <npc.h>

inherit F_VILLAGER;
inherit F_VENDOR;

void init()
{
    ::init();
    add_action("do_vendor_list", "list");
}

void create()
{
    seteuid(getuid());
    set_name("潘焦", ({ "pan chao", "pan", "chao" }));
    set_race("human");
    set_class("commoner");
    set_level(10);
    set("gender", "male");
    set("age", 45);
    set("long", "一個四十來歲的乾瘦老頭，鬢角已見斑白，守著小庫房裡堆得滿坑滿谷的貨物，專賣些外頭見不著的稀奇玩意兒，生意好得出奇。他一雙眼珠子骨碌碌地轉，算盤打得比誰都精。
");
    // merchandise 的數字是庫存份數，價錢是各物品自己的 value。
    set("merchandise", ([
        "/d/npc/obj/ancient_bag" : 20,
        "/d/chin/npc/obj/ointment" : 50,               // 回陽五龍膏，一張 50 兩銀子
        "/d/chin/npc/obj/blue_poison_blade" : 2,  // 藍涎刀，5000 兩銀子
        "/d/chin/npc/obj/gone_pill" : 30,              // 苦退丹
        "/d/npc/obj/super_skin" : 2,                 // 混元一氣袋，1000 兩銀子
        "/d/chin/npc/obj/clear_potion" : 10,           // 天清玉露，一瓶 320 兩銀子
        "/obj/dust" : 5,                               // 化屍粉，一份 500 兩銀子
        "/d/chin/npc/obj/lightning_bomb" : 1,          // 霹靂雷火彈，一顆 50 兩金子（使用者定案，2027-01-01）
    ]));
    set_power("C");
    setup();
}
