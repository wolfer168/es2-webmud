// /d/obj/snow_ape_pelt.c — 雪白猿皮（雪白巨猿的特產，全價 300 兩銀子；使用者指示，2027-01-01）。
// 解牲技巧分解野獸所得（使用者定案，2027-01-01；設計見 docs/AREA_XUESHAN.md「解牲技巧」）。
// 雪嶺村皮貨攤照 butcher_price 全價收購；別處不收，當鋪照 value 算（value 是全價的 5/8，賣斷八成＝半價）。

inherit COMBINED_ITEM;

void create()
{
    set_name("雪白猿皮", ({ "snow ape pelt", "snow", "ape", "pelt", "hide", "skin" }));
    if( !clonep() ) {
        set("unit", "疊");
        set("base_unit", "張");
        set("butcher_price", 30000);        // 皮貨攤收購的全價（文錢）
        set("base_value", 18750);       // 當鋪：賣斷八成＝全價的一半
        set("base_weight", 1500);
        set("butcher_goods", 1);
        set("long", "一張雪白的長毛猿皮，毛長過指，蓬鬆柔軟，抖一抖便落下幾縷銀絲，連一根雜毛也找不到。\n");
    }
    set_amount(1);
    setup();
}
