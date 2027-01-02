// /d/obj/toad_venom.c — 蟾酥（鬼臉蟾的特產，全價 150 兩銀子；使用者指示，2027-01-01）。
// 解牲技巧分解野獸所得（使用者定案，2027-01-01；設計見 docs/AREA_XUESHAN.md「解牲技巧」）。
// 雪嶺村皮貨攤照 butcher_price 全價收購；別處不收，當鋪照 value 算（value 是全價的 5/8，賣斷八成＝半價）。

inherit COMBINED_ITEM;

void create()
{
    set_name("蟾酥", ({ "toad venom", "toad", "venom" }));
    if( !clonep() ) {
        set("unit", "堆");
        set("base_unit", "塊");
        set("butcher_price", 15000);        // 皮貨攤收購的全價（文錢）
        set("base_value", 9375);       // 當鋪：賣斷八成＝全價的一半
        set("base_weight", 100);
        set("butcher_goods", 1);
        set("long", "從鬼臉蟾耳後刮下來的白漿，晾乾後結成一小塊，聞著有股辛辣的腥氣，沾上手便一陣發麻。\n");
    }
    set_amount(1);
    setup();
}
