// /d/obj/tiger_bone.c — 虎骨（白額虎、破蠡的特產，全價 300 兩銀子；使用者指示，2027-01-01）。
// 解牲技巧分解野獸所得（使用者定案，2027-01-01；設計見 docs/AREA_XUESHAN.md「解牲技巧」）。
// 雪嶺村皮貨攤照 butcher_price 全價收購；別處不收，當鋪照 value 算（value 是全價的 5/8，賣斷八成＝半價）。

inherit COMBINED_ITEM;

void create()
{
    set_name("虎骨", ({ "tiger bone", "tiger", "bone" }));
    if( !clonep() ) {
        set("unit", "堆");
        set("base_unit", "根");
        set("butcher_price", 30000);        // 皮貨攤收購的全價（文錢）
        set("base_value", 18750);       // 當鋪：賣斷八成＝全價的一半
        set("base_weight", 1500);
        set("butcher_goods", 1);
        set("long", "一截粗壯的虎骨，骨質堅硬沉實，拿在手裡沉甸甸的，藥鋪裡的人最愛收這種東西。\n");
    }
    set_amount(1);
    setup();
}
