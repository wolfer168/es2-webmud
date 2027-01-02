// /d/obj/wild_beast_meat.c — 猛獸肉（全價 25 兩銀子）。
// 解牲技巧分解野獸所得（使用者定案，2027-01-01；設計見 docs/AREA_XUESHAN.md「解牲技巧」）。
// 雪嶺村皮貨攤照 butcher_price 全價收購；別處不收，當鋪照 value 算（value 是全價的 5/8，賣斷八成＝半價）。

inherit COMBINED_ITEM;

void create()
{
    set_name("猛獸肉", ({ "wild beast meat", "wild", "beast", "meat" }));
    if( !clonep() ) {
        set("unit", "堆");
        set("base_unit", "塊");
        set("butcher_price", 2500);        // 皮貨攤收購的全價（文錢）
        set("base_value", 1562);       // 當鋪：賣斷八成＝全價的一半
        set("base_weight", 800);
        set("butcher_goods", 1);
        set("long", "一塊暗紅色的粗肉，筋絡又粗又韌，是從虎熊之類的猛獸身上割下來的。\n");
    }
    set_amount(1);
    setup();
}
