// /d/obj/black_dragon_bone.c — 黑龍骨（全價 800 兩銀子）。
// 解牲技巧分解野獸所得（使用者定案，2027-01-01；設計見 docs/AREA_XUESHAN.md「解牲技巧」）。
// 雪嶺村皮貨攤照 butcher_price 全價收購；別處不收，當鋪照 value 算（value 是全價的 5/8，賣斷八成＝半價）。

inherit COMBINED_ITEM;

void create()
{
    set_name("黑龍骨", ({ "black dragon bone", "black", "dragon", "bone" }));
    if( !clonep() ) {
        set("unit", "堆");
        set("base_unit", "根");
        set("butcher_price", 80000);        // 皮貨攤收購的全價（文錢）
        set("base_value", 50000);       // 當鋪：賣斷八成＝全價的一半
        set("base_weight", 3000);
        set("butcher_goods", 1);
        set("long", "一截粗如兒臂的黑龍骨，沉甸甸的，敲起來鏗然作響，像是鐵鑄的一般。\n");
    }
    set_amount(1);
    setup();
}
