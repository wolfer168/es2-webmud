// /d/snow/clan_room.h — 幫派大廳、藥舖、庫房三個範本共用的部分。
// 設計見 docs/CLAN_HALL.md。每個幫派各有一份複本，由 /daemon/misc/clan_d.c 產生，
// 複本記著自己屬於哪個幫派（clan_name）；只有該幫幫眾與巫師進得來。

// 房間重置（約半小時一次）：原有的物件照常補齊（大廳水缸補滿水），庫房另外補滿貨。
// 重置不會清掉地上原有的東西。
void reset()
{
    ::reset();
    if( clonep() && function_exists("restock", this_object()) )
        this_object()->restock();
}

// 不是這個幫派的人一律進不來（巫師除外）。
// 範本本身不屬於任何幫派：斷線重連、在最後樂園打 out、或把大廳存成起點後上線，
// 遊戲只記得房間的檔名（不含複本編號），人會先被送到範本。範本照收，
// 進來後立刻改送到他自己幫派的那一間；已經不是幫眾的，送到雪亭鎮廣場西邊
// （使用者指示，2026-12-07）。
void send_to_copy(object ob)
{
    string clan, key;
    object dest;

    if( !objectp(ob) || environment(ob) != this_object() ) return;
    key = ([ "/d/snow/clan_hall" : "hall", "/d/snow/clan_herb" : "herb",
             "/d/snow/clan_store" : "store", "/d/snow/clan_arena" : "arena" ])[base_name(this_object())];
    if( stringp(clan = ob->query("clan/clan_name")) && stringp(key) )
        dest = "/daemon/misc/clan_d"->query_room(clan, key);
    if( !objectp(dest) || !ob->move(dest) )
        ob->move("/d/snow/square_w");
}

int receive_object(object ob, int from_inventory)
{
    if( userp(ob) && !wizardp(ob) && clonep()
    &&  (!query("clan_name") || ob->query("clan/clan_name") != query("clan_name")) )
        return 0;
    return ::receive_object(ob, from_inventory);
}

void init()
{
    object me = this_player();

    ::init();
    if( me && userp(me) && !wizardp(me) && environment(me) == this_object() ) {
        // 範本：送回自己幫派的那一間。
        if( !clonep() ) {
            send_to_copy(me);
            return;
        }
        // 萬一有人用別的方法進了別家的房間，請他回到廣場中央。
        if( !query("clan_name") || me->query("clan/clan_name") != query("clan_name") ) {
            tell_object(me, "這裡不是閣下該來的地方﹐你只得退了出去。\n");
            me->move("/d/snow/square");
            return;
        }
    }
    // 各房間自己的指令（例如庫房的 list、buy）。
    if( function_exists("room_actions", this_object()) )
        this_object()->room_actions();
}

// 複本由幫派管理程式保管，出口連著另外兩間複本，不能被閒置清除。
int clean_up(int inherited)
{
    if( clonep() ) return 1;
    return ::clean_up(inherited);
}
