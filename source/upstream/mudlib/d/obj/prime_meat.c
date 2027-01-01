// /d/obj/prime_meat.c — 精肉（全價 8 兩銀子）。
// 解牲技巧分解野獸所得（使用者定案，2027-01-01；設計見 docs/AREA_XUESHAN.md「解牲技巧」）。
// 雪嶺村皮貨攤照 butcher_price 全價收購；別處不收，當鋪照 value 算（value 是全價的 5/8，賣斷八成＝半價）。

inherit COMBINED_ITEM;

void create()
{
    set_name("精肉", ({ "prime meat", "prime", "meat" }));
    if( !clonep() ) {
        set("unit", "堆");
        set("base_unit", "塊");
        set("butcher_price", 800);        // 皮貨攤收購的全價（文錢）
        set("base_value", 500);       // 當鋪：賣斷八成＝全價的一半
        set("base_weight", 500);
        set("butcher_goods", 1);
        set("long", "一塊紋理細緻的好肉，是從鹿、狼這類大獸身上割下的精華，肉質結實。\n");
    }
    set_amount(1);
    setup();
}
