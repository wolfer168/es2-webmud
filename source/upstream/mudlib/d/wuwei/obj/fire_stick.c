// fire_stick.c — 火摺子：任務三（糧倉失火）在糧倉焦黑麻袋底下翻出的線索。
// 房間裡找到的東西放 d/wuwei/obj/；不綁定取得者（別人轉手來交也算數）。

inherit ITEM;

void create()
{
    set_name("火摺子", ({ "fire stick", "stick", "tinder" }));
    set_weight(50);
    setup();
    set("unit", "支");
    set("value", 0);
    set("wuwei_clue", "fire");
    set("long",
        "一支燒剩半截的火摺子，竹筒口的蠟封上印著小小的戳記，\n"
        "不是軍中常見的樣式。\n");
}
