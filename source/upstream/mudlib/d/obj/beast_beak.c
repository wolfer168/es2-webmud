// /d/obj/beast_beak.c — 赤紅獸喙（雍和的特產，全價 700 兩銀子；使用者指示，2027-01-01）。
// 解牲技巧分解野獸所得（使用者定案，2027-01-01；設計見 docs/AREA_XUESHAN.md「解牲技巧」）。
// 雪嶺村皮貨攤照 butcher_price 全價收購；別處不收，當鋪照 value 算（value 是全價的 5/8，賣斷八成＝半價）。

inherit COMBINED_ITEM;

void create()
{
    set_name("赤紅獸喙", ({ "crimson beast beak", "crimson", "beast", "beak" }));
    if( !clonep() ) {
        set("unit", "堆");
        set("base_unit", "隻");
        set("butcher_price", 70000);        // 皮貨攤收購的全價（文錢）
        set("base_value", 43750);       // 當鋪：賣斷八成＝全價的一半
        set("base_weight", 800);
        set("butcher_goods", 1);
        set("long", "一隻彎鉤似的鳥喙，通體赤紅如染，尖端鋒利得能刮下鐵屑，長在那猿身獸軀上，看了叫人心裡發毛。\n");
    }
    set_amount(1);
    setup();
}
