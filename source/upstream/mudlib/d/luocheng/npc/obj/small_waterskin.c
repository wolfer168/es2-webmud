// /d/luocheng/npc/obj/small_waterskin.c — 羅城：小水袋（羅城客棧掌櫃販售）。
// 舊站各地客棧賣的「小水袋(Skin)」，五十文錢（reference/es2_records/es2tips/2014-03-15-小店-平陽山山腳.txt 等）。
// 純容器，買到手時已裝滿清水，喝完可以用 fill 從其他水源裝；寫法照 /d/npc/obj/waterskin.c，容量小一半。
// 2026-12-29 使用者指示：羅城客棧賣小水袋（原設計的菊花露袋不用）。

inherit CONTAINER_ITEM;

// 液體 volume 單位：1000 = 1 升（見 std/item/liquid.c 的 short() 換算）
#define SKIN_CAPACITY 5000   // 5 公升

void create()
{
    seteuid(getuid());   // 產生時要順便裝一袋清水，需要有效 UID 才能 new()
    set_name("小水袋", ({ "small water skin", "skin" }));
    set_weight(300);
    set_max_encumbrance(SKIN_CAPACITY);
    set("liquid_container", 1);
    if( !clonep() ) {
        set("unit", "個");
        set("value", 50);
        set("long", "一個縫得密密實實的小皮袋﹐裝不了多少水﹐掛在腰間倒也不礙事。\n");
    }
    setup();
    if( clonep() ) {
        object w = new("/obj/water");
        w->set_volume(SKIN_CAPACITY);
        w->move(this_object());
    }
}
