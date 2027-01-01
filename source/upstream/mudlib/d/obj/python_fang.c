// /d/obj/python_fang.c — 蟒牙（千年白蟒的特產，全價 250 兩銀子；使用者指示，2027-01-01）。
// 解牲技巧分解野獸所得（使用者定案，2027-01-01；設計見 docs/AREA_XUESHAN.md「解牲技巧」）。
// 雪嶺村皮貨攤照 butcher_price 全價收購；別處不收，當鋪照 value 算（value 是全價的 5/8，賣斷八成＝半價）。

inherit COMBINED_ITEM;

void create()
{
    set_name("蟒牙", ({ "python fang", "python", "fang" }));
    if( !clonep() ) {
        set("unit", "堆");
        set("base_unit", "顆");
        set("butcher_price", 25000);        // 皮貨攤收購的全價（文錢）
        set("base_value", 15625);       // 當鋪：賣斷八成＝全價的一半
        set("base_weight", 100);
        set("butcher_goods", 1);
        set("long", "一顆彎鉤似的長牙，比人的手指還長，牙尖磨得發亮，上頭還留著一道細細的血槽。\n");
    }
    set_amount(1);
    setup();
}
