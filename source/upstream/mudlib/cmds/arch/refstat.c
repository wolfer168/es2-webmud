// /cmds/arch/refstat.c — 查遊戲伺服器的引用次數，追連續當機用（2026-12-15）。
//
// 遊戲伺服器替每個物件、程式記一個「引用次數」，上限 65535，超過會歸零，
// 歸零後伺服器就會當機或弄壞記憶體。這個指令列出：
//   1. 被引用最多次的物件（引用次數越接近 65535 越危險）；
//   2. 同一個程式複製出最多份的物件（份數越接近 65535 越危險）。
// 只讀不改，arch 以上可用。

inherit F_CLEAN_UP;

#define TOP 15

int main(object me, string arg)
{
    object *obs = objects();
    mapping clones = ([]);
    mixed *top = ({}), *ctop = ({});
    string out, name;
    int i, n;

    // 物件很多（上萬個），只收引用次數偏高的，避免指令跑太久被中止。
    foreach(object ob in obs) {
        if( !objectp(ob) ) continue;
        if( (n = refs(ob)) >= 30 ) top += ({ ({ n, file_name(ob) }) });
        if( clonep(ob) ) clones[base_name(ob)]++;
    }
    top = sort_array(top, (: $2[0] - $1[0] :));
    foreach(name, n in clones) if( n >= 30 ) ctop += ({ ({ n, name }) });
    ctop = sort_array(ctop, (: $2[0] - $1[0] :));

    out = sprintf("目前共有 %d 個物件。\n\n被引用最多次的物件（上限 65535）：\n", sizeof(obs));
    for(i = 0; i < TOP && i < sizeof(top); i++)
        out += sprintf("  %6d  %s\n", top[i][0], top[i][1]);
    out += "\n同一個程式份數最多的（上限 65535）：\n";
    for(i = 0; i < TOP && i < sizeof(ctop); i++)
        out += sprintf("  %6d  %s\n", ctop[i][0], ctop[i][1]);
    write(out);
    log_file("static/REFSTAT", sprintf("[%s]\n%s\n", ctime(time()), out));
    return 1;
}

int help(object me)
{
    write(@HELP
指令格式﹕refstat

列出被引用最多次的物件，以及同一個程式複製最多份的物件，
用來追查伺服器的引用次數是否快要超過上限（65535）。
結果也會記在 /log/static/REFSTAT。
HELP
    );
    return 1;
}
