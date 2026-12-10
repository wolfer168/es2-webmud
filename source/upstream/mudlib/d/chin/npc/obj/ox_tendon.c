// /d/chin/npc/obj/ox_tendon.c — 老牛筋（Tendon），踏天神牛（R14 爛泥塘）擊殺後留下。
// 目前只是材料，沒有用途（使用者，2026-12-10；用途之後再定）。

inherit ITEM;

void create()
{
    set_name("老牛筋", ({ "tendon" }));
    set_weight(300);
    if( !clonep() ) {
        set("unit", "條");
        set("value", 100);
        set("long", "一條從老牛腿上抽出來的牛筋，又粗又韌，用力拉扯也紋絲不斷。\n");
    }
    setup();
}
