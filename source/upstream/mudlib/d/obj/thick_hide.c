// /d/obj/thick_hide.c — 厚皮（全價 150 兩銀子）。
// 解牲技巧分解野獸所得（使用者定案，2027-01-01；設計見 docs/AREA_XUESHAN.md「解牲技巧」）。
// 雪嶺村皮貨攤照 butcher_price 全價收購；別處不收，當鋪照 value 算（value 是全價的 5/8，賣斷八成＝半價）。

inherit COMBINED_ITEM;

void create()
{
    set_name("厚皮", ({ "thick hide", "thick", "hide", "skin" }));
    if( !clonep() ) {
        set("unit", "疊");
        set("base_unit", "張");
        set("butcher_price", 15000);        // 皮貨攤收購的全價（文錢）
        set("base_value", 9375);       // 當鋪：賣斷八成＝全價的一半
        set("base_weight", 800);
        set("butcher_goods", 1);
        set("long", "一張厚實的獸皮，毛色油亮，是從大獸身上完整剝下來的，皮貨商見了都要多看兩眼。\n");
    }
    set_amount(1);
    setup();
}
