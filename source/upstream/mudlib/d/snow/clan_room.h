// /d/snow/clan_room.h — 幫派大廳、藥舖、庫房三個範本共用的部分。
// 設計見 docs/CLAN_HALL.md。每個幫派各有一份複本，由 /daemon/misc/clan_d.c 產生，
// 複本記著自己屬於哪個幫派（clan_name）；只有該幫幫眾與巫師進得來。

#define CLAN_FIREWOOD      "/obj/alchemist/heat_firewood"
#define CLAN_FIREWOOD_EACH 1000     // 每次重置放在地上的燃燒松柴（根）

// 房間重置（約半小時一次）：原有的物件照常補齊，另外在地上再放一千根燃燒中的松柴，
// 地上本來就有的也照放（使用者指示，2026-12-06）。庫房另外補滿貨。
// 重置不會清掉地上原有的東西。範本本身不放。
void reset()
{
    object wood;

    ::reset();
    if( !clonep() ) return;
    wood = new(CLAN_FIREWOOD);
    if( objectp(wood) ) {
        wood->set_amount(CLAN_FIREWOOD_EACH);
        wood->move(this_object());
        if( objectp(wood) ) wood->set_burning(1);
    }
    if( function_exists("restock", this_object()) )
        this_object()->restock();
}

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
    if( me && userp(me) && !wizardp(me) && me->query("clan/clan_name") != query("clan_name") ) {
        tell_object(me, "這裡不是閣下該來的地方﹐你只得退了出去。\n");
        me->move("/d/snow/square");
        return;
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
