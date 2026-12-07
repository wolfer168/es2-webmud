// /d/snow/clan_room.h — 舊版幫派房間範本的轉送空殼（使用者指示，2026-12-07）。
// 幫派房間已搬到 /d/clan（設計見 docs/CLAN_HALL.md）。以前把大廳存成起點、
// 或斷線時人在舊房間的玩家，上線會先來到這裡，立刻轉進自己幫派在 /d/clan 的對應房間；
// 已經不是幫眾的，送到雪亭鎮廣場西邊。巫師可以停留。

void send_to_copy(object ob)
{
    string clan;
    object dest;

    if( !objectp(ob) || environment(ob) != this_object() ) return;
    if( stringp(clan = ob->query("clan/clan_name")) )
        dest = "/daemon/misc/clan_d"->query_room_by_file(clan, base_name(this_object()));
    if( !objectp(dest) || !ob->move(dest) )
        ob->move("/d/snow/square_w");
}

void init()
{
    object me = this_player();

    ::init();
    if( me && userp(me) && !wizardp(me) && environment(me) == this_object() )
        send_to_copy(me);
}
