// /d/swaylan/lunmay/npc/may_wife.c — 冷梅莊 NPC：梅夫人（依水嵐縣設計表）。
// 冷梅莊劍士進階（使用者定案，2027-01-02；docs/martial_arts/冷梅莊_劍士進階.md）：
// 收下九轉冰心丹，給寒梅玉珮。對話照舊站劍士任務紀錄。

#include <npc.h>
inherit F_VILLAGER;

#define TICK 2
#include "/d/npc/storm_chaser.h"
#include "/d/npc/lunmay_swordsman.h"
#define LS_JADE "/d/swaylan/lunmay/npc/obj/lunmay_jade"

void create()
{
    seteuid(getuid());
    set_name("梅夫人", ({ "may" }));
    set_race("human");
    set_class("commoner");
    set_level(5);
    set("gender", "female");
    set("age", 31);
    set("long", @LONG
梅影風的夫人，倚在床頭，面色蒼白如紙，眉目間依稀可見當年的秀麗。她說話時聲音輕細，不時以手帕掩口輕咳。病了這些時日，莊裡上下請遍了大夫，卻始終查不出病因。
LONG
    );
    set("no_slave", 1);   // 任務人物，茅山通靈之術附不上（CLAUDE.md）
    set_skill("unarmed", 10);
    set_skill("dodge", 10);
    set_skill("parry", 10);
    set_power("C");
    setup();
    carry_object("/d/npc/obj/green_cloth")->wear();
    carry_object("/d/npc/obj/pearl_ring")->wear();
}

int accept_object(object who, object ob)
{
    if( !ob->query("ice_heart_pill") ) return 0;     // 歐陽鐘煉的九轉冰心丹（d/rongfu/npc/obj/ice_heart_pill）
    if( !userp(who) || ls_stage(who) != 4 || !ls_disciple(who) || sc_busy(who) ) return 0;
    ls_set_stage(who, 5);
    call_out("drop_item", 1, ob);
    sc_start_lines(who, ({
        ({ "cyn", "$N服下藥，臉色似乎好了一些 ...", 1 }),
        ({ "act", "柔聲說道﹕你也是冷梅的弟子吧，難得你有這份心 ...", 1 }),
        ({ "cyn", "$N想了一下，從枕邊取出一枚玉珮。", 0 }),
        ({ "call", "give_jade", 0 }),
        ({ "act", "微笑著說﹕拿去給你師父吧，希望你可以領悟到冷梅劍法的真諦。", 0 }),
    }));
    return 1;
}

void give_jade(object who)
{
    message_vision(CYN "$N交給$n一條寒梅玉珮。\n" NOR, this_object(), who);
    ls_hand_over(who, LS_JADE);
}

void drop_item(object ob)
{
    if( objectp(ob) && environment(ob) == this_object() ) destruct(ob);
}
