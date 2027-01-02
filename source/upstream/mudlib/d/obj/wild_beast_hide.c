// /d/obj/wild_beast_hide.c — 猛獸皮（全價 400 兩銀子）。
// 解牲技巧分解野獸所得（使用者定案，2027-01-01；設計見 docs/AREA_XUESHAN.md「解牲技巧」）。
// 雪嶺村皮貨攤照 butcher_price 全價收購；別處不收，當鋪照 value 算（value 是全價的 5/8，賣斷八成＝半價）。

inherit COMBINED_ITEM;

void create()
{
    set_name("猛獸皮", ({ "wild beast hide", "wild", "beast", "hide", "skin" }));
    if( !clonep() ) {
        set("unit", "疊");
        set("base_unit", "張");
        set("butcher_price", 40000);        // 皮貨攤收購的全價（文錢）
        set("base_value", 25000);       // 當鋪：賣斷八成＝全價的一半
        set("base_weight", 1500);
        set("butcher_goods", 1);
        set("long", "一張又厚又硬的猛獸皮，斑紋分明，刀劍劃上去只留下一道白痕。\n");
    }
    set_amount(1);
    setup();
}
