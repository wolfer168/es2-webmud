/* 修羅面（ashura mask）：阿修羅專用，膽識+5、定力-5、攻勢等級+30、攻擊能力值+30（使用者定案，2026-12-28）。
 * 羅城收魂傘任務的獎品（交出 63～80 隻時十二件種族裝備隨機一件；d/luocheng/npc/soul_umbrella.h）。 */
#include <ansi.h>
#include <armor.h>

inherit F_HEAD_EQ;

// 種族裝備：只有阿修羅能穿戴。
varargs int wear(string on_part)
{
    object owner = environment();

    if( objectp(owner) && owner->query_race() != "ashura" )
        return notify_fail("只有阿修羅才能穿戴這樣東西。\n");
    return ::wear(on_part);
}

void create()
{
    set_name("修羅面", ({ "ashura mask", "mask", "helmet" }));
    set_weight(900);
    setup_head_eq();

    if( !clonep() ) {
        set("unit", "張");
        set("value", 30000);
        set("long", "一張赤銅打成的面具﹐眉骨高高隆起﹐兩排獠牙咬得死緊﹐眼洞後頭黑沉沉的。戴上之後胸中一股戾氣直往上衝﹐只想找人拚個你死我活﹐心神卻怎麼也靜不下來。\n");
        set("wear_as", "head_eq");
        set("apply_armor/head_eq", ([
            "cor": 5,
            "cps": -5,
            "intimidate": 30,
            "attack": 30,
        ]));
    }
    setup();
}
