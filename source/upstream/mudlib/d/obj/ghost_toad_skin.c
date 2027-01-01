// /d/obj/ghost_toad_skin.c — 鬼臉蟾皮（鬼臉蟾的特產，全價 180 兩銀子；使用者指示，2027-01-01）。
// 解牲技巧分解野獸所得（使用者定案，2027-01-01；設計見 docs/AREA_XUESHAN.md「解牲技巧」）。
// 雪嶺村皮貨攤照 butcher_price 全價收購；別處不收，當鋪照 value 算（value 是全價的 5/8，賣斷八成＝半價）。

inherit COMBINED_ITEM;

void create()
{
    set_name("鬼臉蟾皮", ({ "ghost toad skin", "ghost", "toad", "skin", "hide" }));
    if( !clonep() ) {
        set("unit", "疊");
        set("base_unit", "張");
        set("butcher_price", 18000);        // 皮貨攤收購的全價（文錢）
        set("base_value", 11250);       // 當鋪：賣斷八成＝全價的一半
        set("base_weight", 400);
        set("butcher_goods", 1);
        set("long", "一張滿是疙瘩的蟾皮，攤平了看，那些疙瘩仍排成一張咧嘴的鬼臉，邊緣還滲著一點黏滑的毒液。\n");
    }
    set_amount(1);
    setup();
}
