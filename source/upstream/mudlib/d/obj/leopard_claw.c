// /d/obj/leopard_claw.c — 豹爪（炎豹的特產，全價 100 兩銀子；使用者指示，2027-01-01）。
// 解牲技巧分解野獸所得（使用者定案，2027-01-01；設計見 docs/AREA_XUESHAN.md「解牲技巧」）。
// 雪嶺村皮貨攤照 butcher_price 全價收購；別處不收，當鋪照 value 算（value 是全價的 5/8，賣斷八成＝半價）。

inherit COMBINED_ITEM;

void create()
{
    set_name("豹爪", ({ "leopard claw", "leopard", "claw" }));
    if( !clonep() ) {
        set("unit", "堆");
        set("base_unit", "隻");
        set("butcher_price", 10000);        // 皮貨攤收購的全價（文錢）
        set("base_value", 6250);       // 當鋪：賣斷八成＝全價的一半
        set("base_weight", 200);
        set("butcher_goods", 1);
        set("long", "一隻豹爪，五根爪子彎得像小鉤，收在肉墊裡看不出來，一撥開便露出雪亮的尖端。\n");
    }
    set_amount(1);
    setup();
}
