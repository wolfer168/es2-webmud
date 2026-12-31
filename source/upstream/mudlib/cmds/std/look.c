/*---
description: The look command
author: Annihilator <taedlar@gmail.com>
---*/

#pragma save_binary

#include <room.h>
#include <ansi.h>

inherit F_CLEAN_UP;

private int living_desc_wrap_width = 70;
private int item_desc_wrap_width = 70;

int look_item(object me, object obj);
string format_item_long(object obj);
int look_living(object me, object obj);

void create() {
    seteuid (getuid());
}

int main (object me, string arg) {
    object obj;
    int result;

    if (me->query_temp("block_msg/vision"))
        return notify_fail ("你現在什麼也看不到﹗\n");

    if (arg) {
        if ((obj = present (arg, me)) ||
            (obj = present (arg, environment(me)))) 
            if (obj->is_character())
                result = look_living (me, obj);
            else
                result = look_item (me, obj);
    }

    if (!result && environment(me))
        return environment(me)->do_look (me, arg);

    return result;
}

int look_item (object me, object obj) {
    mixed *inv;

    me->start_more_if_needed (format_item_long (obj));
    inv = all_inventory(obj);
    if( sizeof(inv) ) {
        // if too many items, show a simple message -dragoon
        if( sizeof(inv) < 30 ) {
            inv = map_array(inv, "inventory_look", this_object() );
            message("vision", sprintf("裡面有﹕\n  %s\n",
                implode(inv, "\n  ") ), me); }
        else tell_object(me, YEL"裡面雜七雜八的放著許多東西..\n"NOR);
    }
    return 1;
}

// 物品（裝備、武器、道具）的敘述照房間敘述的排版顯示（使用者指示，2026-12-31）：
// 寫成一整段，每行寬 70，收尾標點不放行首；原本手動斷的行接回去重排。
// 段首不空格（使用者指示，2026-12-31；房間敘述照舊空四格）。
// 下一行以空白（半形或全形）開頭、或中間空一行，視為新的一段，另起一行。
// 例外：設了 preformatted_long 的物品與留言板照原文顯示（書信、地圖、詩句、指令表、
// 儲物箱、賭桌這類要保留排版或會列表格的）。
// 要不要照原文顯示。留言板一律照原文（認共用程式 std/bboard，不必重載留言板）。
// 物品檔 update 之後，世上已有的舊複製品身上沒有新標記，所以也看藍本（剛 update 過的那份），
// 不必重開遊戲或重新複製就會生效。
// inherits() 要共用檔正在記憶體裡才準，所以也看 long() 是哪個程式提供的。
int is_board (object obj) {
    string prog;

    if (inherits (BULLETIN_BOARD, obj))
        return 1;
    prog = function_exists ("long", obj);
    if (!stringp (prog))
        return 0;
    if (prog[0..0] == "/")
        prog = prog[1..];
    if (prog[<2..] == ".c")
        prog = prog[0..<3];
    return prog == BULLETIN_BOARD[1..];
}

int is_preformatted (object obj) {
    object bp;

    if (obj->query ("preformatted_long"))
        return 1;
    if (is_board (obj))
        return 1;
    if (clonep (obj) && objectp (bp = find_object (base_name (obj)))
    &&  bp->query ("preformatted_long"))
        return 1;
    return 0;
}

string format_item_long (object obj) {
    string str, *lines, *paras, para, line;

    str = obj->long();
    if (!stringp (str) || str == "")
        return str;
    if (is_preformatted (obj))
        return str;

    lines = explode (replace_string (str, "\r", ""), "\n");
    paras = ({});
    para = 0;
    foreach (line in lines) {
        string trimmed = line;

        // 去掉行首的半形、全形空白。
        while (strlen (trimmed) && (trimmed[0] == ' ' || trimmed[0] == '\t'))
            trimmed = trimmed[1..];
        while (strsrch (trimmed, "　") == 0)
            trimmed = trimmed[strlen ("　")..];

        if (trimmed == "") {
            if (para) paras += ({ para });
            para = 0;
            continue;
        }
        if (para && trimmed != line) {
            // 行首有空白：另起一段。
            paras += ({ para });
            para = 0;
        }
        para = para ? para + "\n" + trimmed : trimmed;
    }
    if (para) paras += ({ para });

    return implode (map_array (paras,
        (: cjk_wrap ($1, item_desc_wrap_width) :)), "\n") + "\n";
}

int look_living (object me, object obj) {
    string str, pro, race;
    mixed *inv;
    int age;

    if (me != obj)
        message ("vision", me->name() + "正盯著你看﹐不知道打些什麼主意。\n", obj);

    str = cjk_wrap (obj->long(), living_desc_wrap_width) + "\n";

    pro = (me == obj) ? gender_self (obj->query ("gender")) : gender_pronoun (obj->query ("gender"));

    race = obj->query_race();
    // 練武用的假人、木樁是死物，不顯示外貌與年齡。
    if ((string)obj->query("humanoid") && intp(age = obj->query("age"))
    &&  !obj->query("training_dummy")) {
        string age_str = (age > 10) ? ("約" + chinese_number (age / 10 * 10) + "多歲") : "不到十歲";

        if (race == "human")
            // 人類不顯示種族，直接接最高屬性的外貌描述。
            str += cjk_wrap (
                sprintf ("%s%s，%s看起來%s。",
                    obj->name(),
                    RACE_D (race)->query_appearance (obj),
                    pro,
                    age_str),
                living_desc_wrap_width) + "\n";
        else {
            // 其他種族一律顯示「屬於某某族」；中文名本身已有「族」字（人類族）就不重複。
            string race_name = to_chinese (race);
            if (race_name[<3..] != "族") race_name += "族";
            str += cjk_wrap (
                sprintf ("%s屬於%s，%s%s。%s看起來%s。",
                    obj->name(),
                    race_name,
                    pro,
                    RACE_D (race)->query_appearance (obj),
                    pro,
                    age_str),
                living_desc_wrap_width) + "\n";
        }
    }

    inv = all_inventory (obj);
    if (sizeof(inv)) {
        inv = map_array(inv, "inventory_look", this_object(), obj->is_corpse()? 0 : 1 );
        inv -= ({ 0 });
        if (sizeof(inv))
            str += sprintf (obj->is_corpse() ? "%s的遺物有﹕\n%s\n" : "%s身上帶著﹕\n%s\n",
                pro,
                implode (inv, "\n")
            );
    }

    message ("vision", str, me);
    return 1;
}

string inventory_look(object obj, int flag) {
    string str;

    str = obj->short();
    // 已裝備的物品以全形「Ｖ」標示，和 inventory 一致。
    if (obj->query("equipped"))
        str = HIY "Ｖ" + str + NOR;
    else if( !flag )
        str = "　" + str;
    else
        return 0;

    return str;
}

int help (object me) {
    write (@HELP
指令格式: look [<物品>|<生物>|<方向>]
 
這個指令讓你查看你所在的環境、某件物品、生物、或是方向。 
HELP
);
    return 1;
}

