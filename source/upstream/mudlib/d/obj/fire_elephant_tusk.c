// /d/obj/fire_elephant_tusk.c — 炎象牙（太炎魔象的特產，全價 500 兩銀子；使用者指示，2027-01-01）。
// 解牲技巧分解野獸所得（使用者定案，2027-01-01；設計見 docs/AREA_XUESHAN.md「解牲技巧」）。
// 雪嶺村皮貨攤照 butcher_price 全價收購；別處不收，當鋪照 value 算（value 是全價的 5/8，賣斷八成＝半價）。

inherit COMBINED_ITEM;

void create()
{
    set_name("炎象牙", ({ "fire elephant tusk", "fire", "elephant", "tusk" }));
    if( !clonep() ) {
        set("unit", "堆");
        set("base_unit", "根");
        set("butcher_price", 50000);        // 皮貨攤收購的全價（文錢）
        set("base_value", 31250);       // 當鋪：賣斷八成＝全價的一半
        set("base_weight", 4000);
        set("butcher_goods", 1);
        set("long", "一根彎如新月的巨牙，牙身泛著一層淡淡的紅光，尖端焦黑一片，彷彿曾經頂穿過燒紅的鐵壁。\n");
    }
    set_amount(1);
    setup();
}
