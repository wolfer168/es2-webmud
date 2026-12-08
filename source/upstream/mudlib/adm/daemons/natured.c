

#include <localtime.h>

#define TIME_TICK (time()*60%1892160000) // cycle between 1970-01-01 00:00:00 and 2030-01-01 00:00:00

static int current_day_phase;
mapping *day_phase;

string *weather_msg = ({
    "天空中萬里無雲",
    "幾朵淡淡的雲彩妝點著清朗的天空",
    "白雲在天空中飄來飄去",
    "厚厚的雲層堆積在天邊",
    "天空中烏雲密佈",
});

private mapping *read_table(string file);
private void init_day_phase();

private void
create()
{
    seteuid (MUDLIB_UID);
    day_phase = read_table("/adm/etc/nature/day_phase");
    init_day_phase();
}

// 依照遊戲時鐘算出現在屬於哪個天色階段，並排定下一次換天色的時間。
//
// day_phase 表裡第 k 個階段從「第 0 到第 k 個階段長度的總和」那一分開始
// （東方微曦 4:00、日出 6:00、上午 9:00、正午 12:00、午後 15:00、傍晚 18:00、
// 入夜 20:00、午夜 24:00 即 0:00）。舊版開機時用這個算法，之後換階段卻改用
// 「目前階段的長度」排下一次，兩邊對不上，天色會依開機時間整個偏掉；
// 現在每次換階段都重新對照時鐘計算，天色永遠跟 time 顯示的時辰一致。
//
// 遊戲裡 1 分鐘 = 現實 1 秒，所以剩下的分鐘數可以直接當 call_out 秒數。
private int
sync_day_phase()
{
    mixed *local;
    int i, t;

    local = localtime(TIME_TICK);
    t = local[LT_HOUR] * 60 + local[LT_MIN];	// 今天第幾分鐘

    i = 0;
    foreach(mapping phase in day_phase) {
	if( t < phase["length"] ) break;
	t -= (int)phase["length"];
	i++;
    }

    current_day_phase = (i==0? sizeof(day_phase)-1: i - 1);

    remove_call_out("update_day_phase");
    if( i >= sizeof(day_phase) ) i = 0;	// 長度總和不足一天時的保護
    t = (int)day_phase[i]["length"] - t;
    call_out("update_day_phase", t > 0 ? t : 1);
    return current_day_phase;
}

private void
init_day_phase()
{
    sync_day_phase();
}

private void
update_day_phase()
{
    object* rcpt;
    int old_phase = current_day_phase;

    if( sync_day_phase() == old_phase ) return;	// 提早觸發就只重排時間

    rcpt = filter( users(), (: objectp($1) && interactive($1)
	&& environment($1) && environment($1)->query("outdoors") :));
    message("outdoor:vision",
	day_phase[current_day_phase]["time_msg"] + "\n", rcpt);
#if 0
    if( !undefinedp(day_phase[current_day_phase]["event_fun"]) )
	call_other(this_object(), day_phase[current_day_phase]["event_fun"]);
#endif
}

string outdoor_room_description()
{
    return "    " + day_phase[current_day_phase]["desc_msg"] + "。\n";
}

varargs mixed
game_time(int flag)
{
    if( flag ) return localtime(TIME_TICK);
    else return CHINESE_D->chinese_date(TIME_TICK);
}

// This function is to read a regular type of data table for day_phase and
// etc.
private mapping *
read_table(string file)
{
    string *line, *field, *format;
    mapping *data;
    int i, rn, fn;

    line = explode(read_file(file), "\n");
    data = ({});
    for(i=0; i<sizeof(line); i++) {
        if( line[i]=="" || line[i][0]=='#' ) continue;
        if( !pointerp(field) ) {
            field = explode( line[i], ":" );
            continue;
        }
        if( !pointerp(format) ) {
            format = explode( line[i], ":" );
            continue;
        }
        break;
    }

    for( rn = 0, fn = 0; i<sizeof(line); i++) {
        if( line[i]=="" || line[i][0]=='#' ) continue;
        if( !fn ) data += ({ allocate_mapping(sizeof(field)) });
        sscanf( line[i], format[fn], data[rn][field[fn]] );
        fn = (++fn) % sizeof(field);
        if( !fn ) ++rn;
    }
    return data;
}


mapping *query_day_phase() { return day_phase; }

void
remove()
{
    remove_call_out();
}

