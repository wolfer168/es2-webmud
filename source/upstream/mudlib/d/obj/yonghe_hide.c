// /d/obj/yonghe_hide.c — 雍和皮（雍和的特產，全價 1200 兩銀子；使用者指示，2027-01-01）。
// 解牲技巧分解野獸所得（使用者定案，2027-01-01；設計見 docs/AREA_XUESHAN.md「解牲技巧」）。
// 雪嶺村皮貨攤照 butcher_price 全價收購；別處不收，當鋪照 value 算（value 是全價的 5/8，賣斷八成＝半價）。

inherit COMBINED_ITEM;

void create()
{
    set_name("雍和皮", ({ "yonghe hide", "yonghe", "hide", "skin" }));
    if( !clonep() ) {
        set("unit", "疊");
        set("base_unit", "張");
        set("butcher_price", 120000);        // 皮貨攤收購的全價（文錢）
        set("base_value", 75000);       // 當鋪：賣斷八成＝全價的一半
        set("base_weight", 2000);
        set("butcher_goods", 1);
        set("long", "一張暗紅色的獸皮，硬毛根根如針，摸上去卻冰涼刺骨，彷彿還帶著甲子峰頂洞裡那股終年不散的陰寒。\n");
    }
    set_amount(1);
    setup();
}
