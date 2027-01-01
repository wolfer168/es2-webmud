// /d/obj/divine_ox_hide.c — 神牛皮（踏天神牛的特產，全價 200 兩銀子；使用者指示，2027-01-01）。
// 解牲技巧分解野獸所得（使用者定案，2027-01-01；設計見 docs/AREA_XUESHAN.md「解牲技巧」）。
// 雪嶺村皮貨攤照 butcher_price 全價收購；別處不收，當鋪照 value 算（value 是全價的 5/8，賣斷八成＝半價）。

inherit COMBINED_ITEM;

void create()
{
    set_name("神牛皮", ({ "divine ox hide", "divine", "ox", "hide", "skin" }));
    if( !clonep() ) {
        set("unit", "疊");
        set("base_unit", "張");
        set("butcher_price", 20000);        // 皮貨攤收購的全價（文錢）
        set("base_value", 12500);       // 當鋪：賣斷八成＝全價的一半
        set("base_weight", 3000);
        set("butcher_goods", 1);
        set("long", "一張厚得像門板的牛皮，上頭還結著幾塊洗不掉的乾泥，拿刀背敲一敲，竟發出悶悶的咚咚聲。\n");
    }
    set_amount(1);
    setup();
}
