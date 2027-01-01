// /d/xueshan/npc/obj/snow_white_gloves.c — 雪白手套。李影蕭戴著（雪山客棧）。
// 新做（使用者定案，2027-01-01）：行動力 10、守勢等級 25、防禦力 10。
#include <ansi.h>
#include <armor.h>

inherit F_HAND_EQ;

void create()
{
    set_name(HIW "雪白手套" NOR, ({ "snow white gloves", "snow", "white", "gloves" }));
    set_weight(300);
    setup_hand_eq();

    if( !clonep() ) {
        set("unit", "副");
        set("value", 30000);
        set("long", "一副雪白的手套，用冰蠶絲和細羊絨交織而成，貼在手上輕若無物，卻又密實得透不進一絲寒風。腕口用銀線繡了一圈蝶翅的紋樣。\n");
        set("wear_as", "hand_eq");
        set("apply_armor/hand_eq", ([
            "move": 10,
            "wittiness": 25,
            "armor": 10,
        ]));
    }
    setup();
}
