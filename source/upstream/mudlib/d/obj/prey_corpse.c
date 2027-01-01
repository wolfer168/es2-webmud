// /d/obj/prey_corpse.c — 獵物的屍體。雪嶺村獵戶的任務（解牲技巧）：接了任務還沒學會的玩家，
// 親手打死野獸時有 5% 機會另外掉一具（adm/daemons/chard.c），直接掉在地上，可以撿起來帶回獵戶人家。
// 設計見 docs/AREA_XUESHAN.md「解牲技巧」（使用者定案，2027-01-01）。

inherit ITEM;

void create()
{
    set_name("獵物的屍體", ({ "prey corpse", "prey", "corpse" }));
    set_weight(15000);
    if( !clonep() ) {
        set("unit", "具");
        set("value", 0);
        set("long", "一頭剛斷氣的野獸，身子還是溫的，血也還沒流乾，趁新鮮扛回去給獵戶看看吧。\n");
        set("butchery_prey", 1);
    }
    setup();
}
