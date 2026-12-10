// /d/chin/npc/obj/ointment.c — 回籠五陽膏（Ointment），潘焦（N32 小庫房）販售，一張 50 兩銀子。
// 貼 (blott) 在自己身上：形體 +5＋神農之術/20、氣 +30＋神農之術/2（目前值，不超過上限）；每貼一次要停 1 tick。
// 設計：docs/AREA_CHIN.md、docs/maps/八穴鬼徑與NPC.xlsx（使用者，2026-12-10）。

inherit ITEM;

void create()
{
    set_name("回籠五陽膏", ({ "ointment" }));
    set_weight(20);
    if( !clonep() ) {
        set("unit", "張");
        set("value", 5000);
        set("long", "一張巴掌大的膏藥，黑亮的藥膏攤在油紙上，透著一股辛辣的藥香。據說是用五種向陽的草藥熬成，貼 (blott) 在身上，一股熱力便會往傷處鑽去，懂得醫藥的人用起來效果更好。\n");
    }
    setup();
}

void init()
{
    add_action("do_blott", "blott");
}

int do_blott(string arg)
{
    object me = this_player();
    int lv;

    if( !id(arg) && arg != "回籠五陽膏" ) return notify_fail("你要貼什麼？\n");
    if( environment() != me ) return notify_fail("你身上沒有這張膏藥。\n");
    if( me->is_busy() ) return notify_fail("你上一個動作還沒有完成。\n");
    lv = me->query_skill("alchemy-medication", 1);
    message_vision("$N撕開油紙，把一張回籠五陽膏貼在身上，一股熱辣辣的藥力立刻往筋骨裡鑽了進去。\n", me);
    me->supplement_stat("HP", 5 + lv / 20);
    me->supplement_stat("kee", 30 + lv / 2);
    me->start_busy(1);
    destruct(this_object());
    return 1;
}
