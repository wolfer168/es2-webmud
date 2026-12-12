// /d/chin/npc/obj/dragon_wood.c — 烏木神龍令（Dragon wood），青邪宮至高信物。
// 劉乙忘玄（d/chin/npc/liuye_the_master_of_grimace.c）身上帶著（使用者指示，2026-12-12）。
// 舊站紀錄見 reference/es2_records/es2_pal/ES2.txt「烏木神龍令(Mark of chin)」：唯一性。
#include <ansi.h>

// 唯一性：世上（玩家身上、容器、地上、當鋪）只會有一面；劉乙忘玄重生時
// 若它還在，就不會拿到，也沒有替代品。
inherit F_UNIQUE;
inherit ITEM;

void create()
{
    set_name(HIK "烏木神龍令" NOR, ({ "dragon wood", "wood" }));
    set_weight(300);
    if( !clonep() ) {
        set("unit", "面");
        set("value", 0);
        set("long",
            "一面巴掌大小的令牌，以千年烏木削成，入手沉甸甸的，木紋細密如鐵。\n"
            "正面陰刻一條盤身昂首的神龍，鱗爪分明，龍目嵌著兩點青玉，幽幽生光；\n"
            "背面只刻「青邪」兩個古拙篆字。此令向來由宮主親自執掌，是青邪宮至\n"
            "高無上的信物，宮中上下見令如見殘蟻師太親臨，無人敢有半分違拗。\n");
    }
    setup();
}
