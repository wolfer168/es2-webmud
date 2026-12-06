// /d/snow/clan_room.h — 幫派大廳、藥舖、庫房三個範本共用的部分。
// 設計見 docs/CLAN_HALL.md。每個幫派各有一份複本，由 /daemon/misc/clan_d.c 產生，
// 複本記著自己屬於哪個幫派（clan_name）；只有該幫幫眾與巫師進得來。

// 不是這個幫派的人一律進不來（巫師除外）。範本本身不屬於任何幫派，玩家也進不去。
int receive_object(object ob, int from_inventory)
{
    if( userp(ob) && !wizardp(ob)
    &&  ob->query("clan/clan_name") != query("clan_name") )
        return 0;
    return ::receive_object(ob, from_inventory);
}

// 萬一有人用別的方法進來，請他回到廣場中央。
void init()
{
    object me = this_player();

    ::init();
    if( !me || !userp(me) || wizardp(me) ) return;
    if( me->query("clan/clan_name") == query("clan_name") ) return;
    tell_object(me, "這裡不是閣下該來的地方﹐你只得退了出去。\n");
    me->move("/d/snow/square");
}

// 複本由幫派管理程式保管，出口連著另外兩間複本，不能被閒置清除。
int clean_up(int inherited)
{
    if( clonep() ) return 1;
    return ::clean_up(inherited);
}
