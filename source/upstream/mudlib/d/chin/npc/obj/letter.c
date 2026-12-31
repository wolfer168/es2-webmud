// /d/chin/npc/obj/letter.c — 信（Letter），劉愾之（V44 驛馬車內）身上帶著，寫給才丐百里七寒。
// 信文取自設計表（docs/maps/八穴鬼徑與NPC.xlsx，使用者 2026-12-10），只統一標點。

inherit ITEM;

void create()
{
    set_name("信", ({ "letter" }));
    set_weight(10);
    if( !clonep() ) {
        set("unit", "封");
        set("value", 0);
        set("long",
            "才丐吾兄：\n"
            "　　蘭承一諾，愚弟遍訪大都小村，期尋動逸後輩。\n"
            "無奈青邪山底，大徹大悟，望歸草野，僻世情。\n"
            "路遇劫難，幸逢持信少年搭救，使愚弟不致喪骨\n"
            "野外荒山，得償隱居夙願……少年一身是膽，\n"
            "俠義心腸，定為才丐所愛，期丐兄瞭吾苦心，授\n"
            "以武業，算報蘭承之諾……\n"
            "　　　　　　　　　　　　　　愚弟 愾之匆筆\n");
    }
    // 書信、地圖、詩句、指令表這類要保留原本排版，look 時不重排（2026-12-31）。
    set("preformatted_long", 1);
    setup();
}
