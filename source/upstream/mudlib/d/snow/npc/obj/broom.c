// /d/snow/npc/obj/broom.c — 掃把（Broom），雪亭鎮魚天的雜貨攤在賣。
// 舊站在斐縣榮記雜貨舖賣「掃帚(Broom)」七文錢（es2tips〈藥鋪 / 藥草 / 藥房〉）；斐縣還沒做，先放魚天這裡（2027-01-02）。
// 清風刀任務：青邪宮枯井底的傻姑阿畋要它掃地（/d/chin/npc/fool_girl.c）。

inherit ITEM;

void create()
{
    set_name("掃把", ({ "broom" }));
    set_weight(600);
    if( !clonep() ) {
        set("unit", "把");
        set("value", 7);
        set("long", "一把竹枝紮成的掃把，柄上磨得光溜溜的，掃起院子來倒也趁手。\n");
    }
    set("atian_broom", 1);   // 阿畋認得的掃把
    setup();
}
