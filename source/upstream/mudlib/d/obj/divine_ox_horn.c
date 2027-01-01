// /d/obj/divine_ox_horn.c — 神牛角（踏天神牛的特產，全價 150 兩銀子；使用者指示，2027-01-01）。
// 解牲技巧分解野獸所得（使用者定案，2027-01-01；設計見 docs/AREA_XUESHAN.md「解牲技巧」）。
// 雪嶺村皮貨攤照 butcher_price 全價收購；別處不收，當鋪照 value 算（value 是全價的 5/8，賣斷八成＝半價）。

inherit COMBINED_ITEM;

void create()
{
    set_name("神牛角", ({ "divine ox horn", "divine", "ox", "horn" }));
    if( !clonep() ) {
        set("unit", "堆");
        set("base_unit", "支");
        set("butcher_price", 15000);        // 皮貨攤收購的全價（文錢）
        set("base_value", 9375);       // 當鋪：賣斷八成＝全價的一半
        set("base_weight", 1500);
        set("butcher_goods", 1);
        set("long", "一支彎彎的粗牛角，角根粗得像一截老樹根，表面磨得烏亮，不知在爛泥塘裡頂過多少年的風雨。\n");
    }
    set_amount(1);
    setup();
}
