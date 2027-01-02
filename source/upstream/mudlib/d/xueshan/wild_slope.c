// /d/xueshan/wild_slope.c — 雪山：荒坡。敘述：新寫。
// 五堂鎮菜田（/d/wutang/field1）往北接林緣（/d/xueshan/forest_edge）的通道（使用者指示，2027-01-01）。
// 與菜田之間要鑽籬笆的破洞（enter 破洞）才過得去，不是一般出口（使用者指示，2027-01-01）。
// 區域文件 docs/AREA_XUESHAN.md。

#include <room.h>

inherit ROOM;

void init()
{
    add_action("do_enter", "enter");
}

int do_enter(string arg)
{
    object me = this_player();

    if( arg != "破洞" ) return 0;
    // 打鬥中也能鑽過去逃走，不攔（使用者指示，2027-01-01）。
    if( me->is_busy() )
        return notify_fail("你現在沒有辦法這麼做。\n");
    message_vision("$N撥開齊腰的野草，彎下身子從籬笆的破洞鑽了過去。\n", me);
    if( !me->move("/d/wutang/field1") ) return 0;
    message("vision", replace_string("$N從籬笆的破洞鑽了進來，褲腳上還沾著幾根草屑。", "$N", me->name()) + "\n", environment(me), me);
    return 1;
}

void create()
{
    set("short", "荒坡");
    set("long", @LONG
菜田的竹籬笆外是一片沒人開墾的荒坡，野草長得齊腰高，籬笆上破了個半人高的大洞，一條歪斜的小徑從洞口穿出草叢，兩旁盡是野豬拱過的爛泥坑。坡上疏疏落落長著幾株老松，松後一片黑壓壓的林子，風從林間吹下來，帶著透骨的寒意與松脂的氣味。
LONG
    );
    set("detail/破洞", "竹籬笆被野豬撞出一個半人高的破洞，斷掉的竹片往兩邊翹開，彎下腰就能鑽 (enter) 回菜田裡去。");
    set("exits", ([
        "north" : "/d/xueshan/forest_edge",
    ]));
    set("outdoors", "snow");
    set("map/area", "雪山");
    setup();
}
