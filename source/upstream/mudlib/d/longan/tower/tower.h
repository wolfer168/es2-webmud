// /d/longan/tower/tower.h — 妖塔各層房間共用（在 inherit ROOM 之後 include）。
// 一、塔裡的鬼魂只在自己那一層飄（每層放 1～2 隻舊站的鬼，使用者指示，2026-12-30），不上下樓、不出塔。
// 二、守樓梯的主要人物（set("tower_guard", 1)）還在，就不讓人往上走。
// 區域文件見 docs/AREA_LONGAN.md。

int valid_leave(object me, string dir)
{
    object ob;

    if( !userp(me) && me->query("life_form") == "ghost" ) {
        if( dir == "up" || dir == "down" ) return 0;
        if( dir == "south" && base_name(this_object()) == "/d/longan/tower/f1_bone_passage" ) return 0;
    }
    if( dir == "up" && userp(me) ) {
        foreach( ob in all_inventory(this_object()) )
            if( ob != me && living(ob) && !userp(ob) && ob->query("tower_guard") )
                return notify_fail(ob->name() + "擋在石梯前﹐不讓你過去。\n");
    }
    return ::valid_leave(me, dir);
}
