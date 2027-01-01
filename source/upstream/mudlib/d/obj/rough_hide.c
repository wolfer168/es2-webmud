// /d/obj/rough_hide.c — 粗皮（全價 30 兩銀子）。
// 解牲技巧分解野獸所得（使用者定案，2027-01-01；設計見 docs/AREA_XUESHAN.md「解牲技巧」）。
// 雪嶺村皮貨攤照 butcher_price 全價收購；別處不收，當鋪照 value 算（value 是全價的 5/8，賣斷八成＝半價）。

inherit COMBINED_ITEM;

void create()
{
    set_name("粗皮", ({ "rough hide", "rough", "hide", "skin" }));
    if( !clonep() ) {
        set("unit", "疊");
        set("base_unit", "張");
        set("butcher_price", 3000);        // 皮貨攤收購的全價（文錢）
        set("base_value", 1875);       // 當鋪：賣斷八成＝全價的一半
        set("base_weight", 400);
        set("butcher_goods", 1);
        set("long", "一張剝得不算齊整的獸皮，毛色駁雜，硝過之後勉強能縫件背心。\n");
    }
    set_amount(1);
    setup();
}
