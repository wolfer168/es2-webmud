// /cmds/arch/clanset.c — 巫師發放、回收幫派信物（arch 以上）。
// 設計見 docs/CLAN_HALL.md（使用者指示，2026-12-06）。
//
//   clanset <玩家ID> <幫派名稱>   發放：把對方編進該幫派、給他幫派信物；幫派名稱沒有的話順便建立。
//   clanset <玩家ID> none         回收：除去對方的幫籍、收回信物。
//
// 對方不在線上也可以：發放或回收先記在 /daemon/misc/clan_d.c，並在他的存檔裡放一枚會自動載入的信物，
// 等他上線、信物載入時才套用。

#include <ansi.h>
#include <login.h>
#include <command.h>

inherit F_CLEAN_UP;

#define CLAN_D   "/daemon/misc/clan_d"
#define SYMBOL   "/obj/clan_symbol"

private int valid_clan_name(string name)
{
    if( strlen(name) > 24 ) return 0;
    foreach(string bad in ({ " ", ":", ",", "\"", "\\", "\n" }))
        if( strsrch(name, bad) >= 0 ) return 0;
    return 1;
}

// 在離線玩家的存檔裡，確認自動載入清單裡有一枚幫派信物。
// 存檔的 autoload 那一行是 save_object 的格式：autoload ({"/obj/a","/obj/b:參數",})
private int ensure_offline_symbol(string id)
{
    string file, text, *lines, *list;
    int i, found;

    file = user_data(id);
    if( !stringp(text = read_file(file)) ) return 0;
    // 存檔不能有空行（restore_object 會判為格式錯誤）。
    lines = filter(explode(text, "\n"), (: $1 != "" :));
    for(i = 0; i < sizeof(lines); i++) {
        if( lines[i][0..8] != "autoload " ) continue;
        found = 1;
        list = restore_variable(lines[i][9..]);
        if( !pointerp(list) ) list = ({});
        if( sizeof(filter(list, (: $1 == SYMBOL || $1[0..strlen(SYMBOL)] == SYMBOL + ":" :))) )
            return 1;
        lines[i] = "autoload " + save_variable(list + ({ SYMBOL }));
        break;
    }
    if( !found ) lines += ({ "autoload " + save_variable(({ SYMBOL })) });
    return write_file(file, implode(lines, "\n") + "\n", 1);
}

int main(object me, string arg)
{
    string id, name, old;
    object who, ob;

    SECURED_ARCH_COMMAND;

    if( !arg || sscanf(arg, "%s %s", id, name) != 2 )
        return notify_fail("指令格式﹕clanset <玩家ID> <幫派名稱>　或　clanset <玩家ID> none\n");
    id = lower_case(id);
    if( name != "none" && !valid_clan_name(name) )
        return notify_fail("幫派名稱太長﹐或含有空白、冒號、逗號、引號這類符號。\n");

    seteuid(getuid());

    // ---- 對方在線上 ----
    if( objectp(who = find_player(id)) ) {
        old = who->query("clan/clan_name");
        if( name == "none" ) {
            if( !stringp(old) ) return notify_fail(who->name(1) + "並不屬於任何幫派。\n");
            CLAN_D->grant(who, "none");
            while( objectp(ob = present("clan symbol", who)) ) destruct(ob);
            tell_object(who, HIY "你被除去了" + old + "的幫籍﹐那枚幫派信物也已收回。\n" NOR);
            write("已回收" + who->name(1) + "(" + id + ")的" + old + "幫籍與信物。\n");
        } else {
            if( !CLAN_D->is_clan(name) ) {
                CLAN_D->register_clan(name);
                write_file("/obj/CLAN", sprintf("[%s] %s 由巫師 %s 設立\n",
                    ctime(time()), name, geteuid(this_player(1))));
                write("新設立幫派﹕" + name + "。\n");
            }
            CLAN_D->grant(who, name);
            if( !present("clan symbol", who) ) {
                ob = new(SYMBOL);
                ob->move(who);
            }
            if( objectp(ob = present("clan symbol", who)) ) ob->refresh_name();
            tell_object(who, HIY "你收到一枚" + name + "的幫派信物﹐從此便是" + name + "的一員了。\n" NOR);
            write("已將" + who->name(1) + "(" + id + ")編入" + name
                + (stringp(old) && old != name ? "（原屬" + old + "）" : "") + "。\n");
        }
#ifdef SAVE_USER
        who->save();
#endif
    }
    // ---- 對方不在線上 ----
    else {
        if( file_size(user_data(id)) <= 0 )
            return notify_fail("沒有 " + id + " 這位玩家。\n");
        if( name != "none" && !CLAN_D->is_clan(name) ) {
            CLAN_D->register_clan(name);
            write_file("/obj/CLAN", sprintf("[%s] %s 由巫師 %s 設立\n",
                ctime(time()), name, geteuid(this_player(1))));
            write("新設立幫派﹕" + name + "。\n");
        }
        if( !ensure_offline_symbol(id) )
            return notify_fail("讀寫 " + id + " 的存檔失敗。\n");
        CLAN_D->set_pending(id, name);
        if( name == "none" )
            write(id + " 不在線上﹐等他上線時回收幫籍與信物。\n");
        else
            write(id + " 不在線上﹐等他上線時編入" + name + "並取得信物。\n");
    }

    log_file("CLAN", sprintf("[%s] clanset %s %s by %s%s\n", ctime(time()), id, name,
        geteuid(this_player(1)), objectp(who) ? "" : " (offline)"));
    return 1;
}

int help(object me)
{
    write(@HELP
指令格式﹕clanset <玩家ID> <幫派名稱>
          clanset <玩家ID> none

發放或回收幫派信物（arch 以上可用）。

  clanset <玩家ID> <幫派名稱>
      把對方編入該幫派（一般幫眾）﹐並給他一枚幫派信物。
      幫派名稱還沒有的話會順便建立﹐之後持有信物的人可以在雪亭鎮廣場西邊
      用 checkin 進入本幫的大廳。對方原本屬於別的幫派時﹐直接改到新幫派。
  clanset <玩家ID> none
      除去對方的幫籍﹐收回信物。

對方不在線上也可以下﹕會在他下次上線時生效。
巫師在雪亭鎮廣場西邊可用 checkin <幫派名稱> 進入任一幫派的大廳。
HELP
    );
    return 1;
}
