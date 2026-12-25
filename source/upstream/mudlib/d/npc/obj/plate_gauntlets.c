// /d/npc/obj/plate_gauntlets.c — 鐵片護手（使用者指示，2026-11-30）：膂力 +1、防禦力 3，價值 14000 文。
// 老松林匪首身上的護手；武威軍營點兵官派「清剿老松林匪首」的差事時，就是要帶回去的證物（docs/AREA_WUWEI.md 任務一）。
#include <armor.h>

inherit F_HAND_EQ;

void create()
{
    set_name("鐵片護手", ({ "iron plate gauntlets", "plate gauntlets", "gauntlets", "gloves" }));
    set_weight(800);
    setup_hand_eq();

    if( !clonep() ) {
        set("unit", "副");
        set("value", 14000);
        set("long",
            "一副縫著鐵片的皮護手，鐵片磨得發亮，掌心的皮面被刀柄磨出了深深的凹痕，\n"
            "腕口內側用刀尖劃著幾道交錯的刻痕。\n");
        set("wear_as", "hand_eq");
        set("apply_armor/hand_eq", ([
            "armor": 3,
            "str": 1,
        ]));
    }

    setup();
}
