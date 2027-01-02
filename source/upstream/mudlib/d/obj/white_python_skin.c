// /d/obj/white_python_skin.c — 白蟒皮（千年白蟒的特產，全價 500 兩銀子；使用者指示，2027-01-01）。
// 解牲技巧分解野獸所得（使用者定案，2027-01-01；設計見 docs/AREA_XUESHAN.md「解牲技巧」）。
// 雪嶺村皮貨攤照 butcher_price 全價收購；別處不收，當鋪照 value 算（value 是全價的 5/8，賣斷八成＝半價）。

inherit COMBINED_ITEM;

void create()
{
    set_name("白蟒皮", ({ "white python skin", "white", "python", "skin", "hide" }));
    if( !clonep() ) {
        set("unit", "疊");
        set("base_unit", "張");
        set("butcher_price", 50000);        // 皮貨攤收購的全價（文錢）
        set("base_value", 31250);       // 當鋪：賣斷八成＝全價的一半
        set("base_weight", 1500);
        set("butcher_goods", 1);
        set("long", "一張雪白的蟒皮，攤開來足有兩三丈長，鱗片一片片疊得整整齊齊，映著光泛出冷冷的銀色。\n");
    }
    set_amount(1);
    setup();
}
