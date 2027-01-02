// /cmds/wiz/damage.c — 開關自己看到的傷害值。
// NEW（使用者指示，2026-12-31）；傷害值由 /adm/daemons/combatd.c 的 damage_viewers() 判斷給誰看。
// 設定記在 option/HIDE_DAMAGE，跟著人物存檔；預設是開的。

#include <command.h>

inherit F_CLEAN_UP;

private void create() { seteuid(getuid()); }

int main(object me, string arg)
{
    int hide;

    SECURED_WIZARD_COMMAND;

    // 不加參數只顯示目前狀態，不改設定。
    if( !arg || arg == "" ) {
        write(me->query("option/HIDE_DAMAGE") ? "傷害值顯示目前是關閉的。\n" : "傷害值顯示目前是開啟的。\n");
        return 1;
    }
    if( arg == "on" ) hide = 0;
    else if( arg == "off" ) hide = 1;
    else return notify_fail("指令格式﹕damage [on|off]\n");

    if( hide ) me->set("option/HIDE_DAMAGE", 1);
    else me->delete("option/HIDE_DAMAGE");

    write(hide ? "傷害值顯示﹕關閉。\n" : "傷害值顯示﹕開啟。\n");
    return 1;
}

int help(object me)
{
    write(@HELP
指令格式﹕damage [on|off]

打開或關閉戰鬥時的傷害值顯示，不加 on、off 就顯示目前是開啟或關閉。
只影響自己看到的畫面，其他巫師各自設定；離線後仍會記得。
預設是開啟。
HELP
    );
    return 1;
}
