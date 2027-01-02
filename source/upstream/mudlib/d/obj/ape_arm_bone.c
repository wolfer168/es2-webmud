// /d/obj/ape_arm_bone.c — 巨猿臂骨（雪白巨猿的特產，全價 200 兩銀子；使用者指示，2027-01-01）。
// 解牲技巧分解野獸所得（使用者定案，2027-01-01；設計見 docs/AREA_XUESHAN.md「解牲技巧」）。
// 雪嶺村皮貨攤照 butcher_price 全價收購；別處不收，當鋪照 value 算（value 是全價的 5/8，賣斷八成＝半價）。

inherit COMBINED_ITEM;

void create()
{
    set_name("巨猿臂骨", ({ "ape arm bone", "ape", "arm", "bone" }));
    if( !clonep() ) {
        set("unit", "堆");
        set("base_unit", "根");
        set("butcher_price", 20000);        // 皮貨攤收購的全價（文錢）
        set("base_value", 12500);       // 當鋪：賣斷八成＝全價的一半
        set("base_weight", 1500);
        set("butcher_goods", 1);
        set("long", "一根又長又直的臂骨，比人的腿骨還粗，骨節處磨得圓潤，看得出這畜生生前臂力驚人。\n");
    }
    set_amount(1);
    setup();
}
