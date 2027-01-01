// /d/obj/demon_elephant_hide.c — 魔象皮（太炎魔象的特產，全價 600 兩銀子；使用者指示，2027-01-01）。
// 解牲技巧分解野獸所得（使用者定案，2027-01-01；設計見 docs/AREA_XUESHAN.md「解牲技巧」）。
// 雪嶺村皮貨攤照 butcher_price 全價收購；別處不收，當鋪照 value 算（value 是全價的 5/8，賣斷八成＝半價）。

inherit COMBINED_ITEM;

void create()
{
    set_name("魔象皮", ({ "demon elephant hide", "demon", "elephant", "hide", "skin" }));
    if( !clonep() ) {
        set("unit", "疊");
        set("base_unit", "張");
        set("butcher_price", 60000);        // 皮貨攤收購的全價（文錢）
        set("base_value", 37500);       // 當鋪：賣斷八成＝全價的一半
        set("base_weight", 5000);
        set("butcher_goods", 1);
        set("long", "一張暗紅色的厚皮，皺褶深得能塞進手指，摸上去還微微發燙，像是底下壓著一盆沒熄的炭火。\n");
    }
    set_amount(1);
    setup();
}
