// /d/longan/npc/obj/chaos_pearl.c — 混沌珠（舊站：妖塔摩雲身上的東西；舊站沒有留下用途，先做成寶物）。
// 區域文件見 docs/AREA_LONGAN.md。

inherit ITEM;

void create()
{
    set_name("混沌珠", ({ "chaos pearl", "pearl" }));
    set_weight(100);
    if( !clonep() ) {
        set("unit", "顆");
        set("value", 20000);
        set("long", "一顆灰濛濛的珠子，裡頭像裝著一團化不開的霧，時濃時淡。握在手裡，耳邊隱約有殺伐之聲，像有千軍萬馬在很遠的地方廝殺。\n");
    }
    setup();
}
