// secret_letter.c — 密信：任務三（糧倉失火）在馬槽草料底下翻出的線索。
// 房間裡找到的東西放 d/wuwei/obj/；不綁定取得者（別人轉手來交也算數）。

inherit ITEM;

void create()
{
    set_name("密信", ({ "secret letter", "letter" }));
    set_weight(10);
    setup();
    set("unit", "封");
    set("value", 0);
    set("wuwei_clue", "letter");
    set("long",
        "一封折得極小的信，字跡工整，筆畫收尾處習慣性地上挑，\n"
        "內容只有短短幾句，似乎是約定碰面的地點。\n");
}
