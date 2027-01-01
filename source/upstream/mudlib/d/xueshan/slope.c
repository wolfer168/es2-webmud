// /d/xueshan/slope.c — 雪山：雪嶺坡道。敘述：新寫。
// 設計：專案設計頁 snowmt/design/index.html（使用者確認，2027-01-01）；區域文件 docs/AREA_XUESHAN.md。

#include <room.h>


inherit ROOM;

void create()
{
    set("short", "雪嶺坡道");
    set("long", @LONG
坡道陡峭，積雪被踩成一級級的雪階，一腳踏上去咯吱作響，稍不留神便要滑倒。坡旁的岩石上釘著幾根木樁，樁上纏著粗麻繩，摸上去又冷又硬，想是村人上下山時拉著借力用的。
LONG
    );
    set("exits", ([
        "eastdown" : "/d/xueshan/foot2",
        "westup" : "/d/xueshan/ridge",
    ]));
    set("outdoors", "snow");
    set("map/area", "雪山");
    setup();
    replace_program(ROOM);
}
