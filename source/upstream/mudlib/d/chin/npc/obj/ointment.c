// /d/chin/npc/obj/ointment.c — 回陽五龍膏（Ointment），潘焦（N32 小庫房）販售，一張 50 兩銀子。
// 貼 (blott) 在自己身上（blott ointment）或同房間的人身上（blott <id>）：形體 +5＋神農之術/20、氣 +30＋神農之術/2（目前值，不超過上限）；藥效看貼的人的神農之術，貼的人停 1 tick。
// 設計：docs/AREA_CHIN.md、docs/maps/八穴鬼徑與NPC.xlsx（使用者，2026-12-10）。

inherit ITEM;

void create()
{
    set_name("回陽五龍膏", ({ "ointment" }));
    set_weight(20);
    if( !clonep() ) {
        set("unit", "張");
        set("value", 5000);
        set("long", "一張巴掌大的膏藥，黑亮的藥膏攤在油紙上，透著一股辛辣的藥香。據說是用五種向陽的草藥熬成，貼 (blott) 在自己或別人身上，一股熱力便會往傷處鑽去，懂得醫藥的人用起來效果更好。\n");
    }
    setup();
}

void init()
{
    add_action("do_blott", "blott");
}

int do_blott(string arg)
{
    object me = this_player(), target;
    int lv;

    if( environment() != me ) return notify_fail("你身上沒有這張膏藥。\n");
    if( !arg || id(arg) || arg == "回陽五龍膏" ) target = me;
    else {
        target = present(arg, environment(me));
        if( !target ) target = present(arg, me);
        if( !target ) return notify_fail("你要把膏藥貼在誰身上？\n");
        if( !target->is_character() || target->is_corpse() )
            return notify_fail("膏藥只能貼在活人身上。\n");
    }
    if( me->is_busy() ) return notify_fail("你上一個動作還沒有完成。\n");

    // 藥效看貼膏藥的人懂不懂醫藥，不看被貼的人。
    lv = me->query_skill("alchemy-medication", 1);
    if( target == me )
        message_vision("$N撕開油紙，把一張回陽五龍膏貼在身上，一股熱辣辣的藥力立刻往筋骨裡鑽了進去。\n", me);
    else
        message_vision("$N撕開油紙，把一張回陽五龍膏貼在$n身上，一股熱辣辣的藥力立刻往$n的筋骨裡鑽了進去。\n", me, target);
    target->supplement_stat("HP", 5 + lv / 20);
    target->supplement_stat("kee", 30 + lv / 2);
    me->start_busy(1);
    destruct(this_object());
    return 1;
}
