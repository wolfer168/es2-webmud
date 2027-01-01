// /d/obj/black_dragon_sinew.c — 黑龍筋（全價 200 兩銀子）。
// 解牲技巧分解野獸所得（使用者定案，2027-01-01；設計見 docs/AREA_XUESHAN.md「解牲技巧」）。
// 雪嶺村皮貨攤照 butcher_price 全價收購；別處不收，當鋪照 value 算（value 是全價的 5/8，賣斷八成＝半價）。

inherit COMBINED_ITEM;

void create()
{
    set_name("黑龍筋", ({ "black dragon sinew", "black", "dragon", "sinew" }));
    if( !clonep() ) {
        set("unit", "束");
        set("base_unit", "條");
        set("butcher_price", 20000);        // 皮貨攤收購的全價（文錢）
        set("base_value", 12500);       // 當鋪：賣斷八成＝全價的一半
        set("base_weight", 600);
        set("butcher_goods", 1);
        set("long", "一條烏黑發亮的龍筋，扯起來又韌又沉，彷彿還帶著寧波湖底的寒氣。\n");
    }
    set_amount(1);
    setup();
}
