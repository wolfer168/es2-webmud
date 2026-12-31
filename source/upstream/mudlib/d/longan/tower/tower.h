// /d/longan/tower/tower.h — 妖塔各層房間共用（在 inherit ROOM 之後 include）。
// 一、塔裡的鬼魂只在自己那一層飄（每層放 1～2 隻舊站的鬼，使用者指示，2026-12-30），不上下樓、不出塔。
// 二、守樓梯的主要人物（set("tower_guard", 1)）還在，就不讓人往上走。
// 區域文件見 docs/AREA_LONGAN.md。

int valid_leave(object me, string dir)
{
    object ob;

    // 妖塔裡的東西都出不了塔（使用者指示，2026-12-31）：塔門只放玩家，以及跟著玩家的隨從
    // （玩家帶進來的跟班要能帶出去）；鬼魂一律出不去。塔裡的主要人物都設了 no_slave，不會被附身帶走。
    if( !userp(me) && dir == "south" && base_name(this_object()) == "/d/longan/tower/f1_bone_passage" ) {
        object leader = me->query_leader();
        if( me->query("life_form") == "ghost" || !objectp(leader) || !userp(leader) ) return 0;
    }
    if( !userp(me) && me->query("life_form") == "ghost" && (dir == "up" || dir == "down") )
        return 0;
    if( dir == "up" && userp(me) ) {
        foreach( ob in all_inventory(this_object()) )
            if( ob != me && living(ob) && !userp(ob) && ob->query("tower_guard") )
                return notify_fail(ob->name() + "擋在石梯前﹐不讓你過去。\n");
    }
    return ::valid_leave(me, dir);
}
