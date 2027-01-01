// /d/obj/black_dragon_scale.c — 黑龍鱗（全價 1500 兩銀子）。
// 解牲技巧分解野獸所得（使用者定案，2027-01-01；設計見 docs/AREA_XUESHAN.md「解牲技巧」）。
// 雪嶺村皮貨攤照 butcher_price 全價收購；別處不收，當鋪照 value 算（value 是全價的 5/8，賣斷八成＝半價）。

inherit COMBINED_ITEM;

void create()
{
    set_name("黑龍鱗", ({ "black dragon scale", "black", "dragon", "scale" }));
    if( !clonep() ) {
        set("unit", "疊");
        set("base_unit", "片");
        set("butcher_price", 150000);        // 皮貨攤收購的全價（文錢）
        set("base_value", 93750);       // 當鋪：賣斷八成＝全價的一半
        set("base_weight", 700);
        set("butcher_goods", 1);
        set("long", "一片巴掌大的黑龍鱗，邊緣鋒利如刀，映著光泛出一層幽幽的綠。\n");
    }
    set_amount(1);
    setup();
}
