// /d/chin/npc/obj/bloodcloth.c — 血衣（Bloodcloth），清風刀任務的起點。
// 青邪宮枯井底的傻姑阿畋交給玩家（/d/chin/npc/fool_girl.c）；舊站之後交給陳韋、褰邵衣、佛心、
// 劉乙忘玄（收下後開鎮心石門）。設計見 docs/AREA_CHIN.md「清風刀任務：阿畋與血衣」。

inherit ITEM;

void create()
{
    set_name("血衣", ({ "bloodcloth" }));
    set_weight(300);
    if( !clonep() ) {
        set("unit", "件");
        set("value", 0);
        set("long", "一件皺巴巴的舊衣裳，衣襟上的血漬早已乾成了黑紅色。內襯上密密麻麻寫滿了血字，筆畫歪斜潦草，看得出寫字的人當時十分倉促。\n");
    }
    set("qingfeng_bloodcloth", 1);
    setup();
}
