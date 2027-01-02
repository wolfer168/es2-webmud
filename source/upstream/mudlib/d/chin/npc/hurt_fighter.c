// /d/chin/npc/hurt_fighter.c — 青邪宮後花園 NPC：受傷的武者（Hurt fighter），小屋內（/d/chin/garden/hut_inside）五位。
// 舊站小屋內的紀錄有五位受傷的武者（使用者提供的舊站紀錄，2027-01-03）；舊站沒留下對話，只寫傷重躺著的樣子。
// 設計見 docs/AREA_CHIN_WAR.md。

inherit "/custom/legacy_npc/legacy_npc";

void create()
{
    seteuid(getuid());
    set_name("受傷的武者", ({ "hurt fighter", "fighter" }));
    set_race("human");
    set_class("fighter");
    set_level(15);
    set("gender", "male");
    set("age", 30);
    set("long", "一個渾身是傷的江湖漢子﹐蜷在牆角動彈不得﹐身上的衣衫被血浸透了又乾﹐乾了又浸﹐手裡卻還死死攥著一柄斷刀。\n");
    set("chat_chance", 3);
    set("chat_msg", ({
        (: command, "emote 靠著牆低低呻吟了一聲﹐又咬牙忍住。" :),
        (: command, "emote 睜開眼睛往屋外望了一眼﹐嘴唇動了動﹐卻說不出話來。" :),
        (: command, "emote 握緊了手裡的斷刀﹐指節都發白了。" :),
    }));
    set_power("C");
    setup();
    set_stat_current("kee", query_stat_maximum("kee") / 5);
}
