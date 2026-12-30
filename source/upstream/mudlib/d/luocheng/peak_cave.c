// /d/luocheng/peak_cave.c — 羅城（六甲山）：甲子峰頂洞。敘述：舊站原文。
// 雍和任務（使用者確認，2026-12-30）：冰牆後是雍和。吃了火靈丹（玩家 temp yonghe_fire）才打得碎冰牆，
// 沒吃就被反彈（舊站原句）。冰牆碎了雍和竄出來（d/luocheng/npc/yonghe.c）；
// 世上沒有雍和時，房間重置就把冰牆長回去、雍和回到牆後（舊站約 30 分鐘一次）。
// 區域文件見 docs/AREA_LUOCHENG.md。

#include <room.h>

inherit ROOM;

#define YONGHE      "/d/luocheng/npc/yonghe"
#define WALL_WHOLE  "冰牆之上有幾條長長的裂縫﹐你可以試試打不打得碎 (break) 這冰牆。"
#define WALL_BROKEN "冰牆碎了一地﹐牆後空蕩蕩的﹐只剩一股腥膻的獸味。"

void init()
{
    ::init();
    add_action("do_break", "break");
}

// 世上還有活著的雍和（冰牆碎過、還沒被打死）。
int yonghe_alive()
{
    foreach( object ob in children(YONGHE) )
        if( clonep(ob) && environment(ob) ) return 1;
    return 0;
}

int do_break(string arg)
{
    object me = this_player(), beast;

    if( arg != "冰牆" && arg != "wall" ) return 0;
    if( me->is_busy() || me->is_fighting() ) return notify_fail("你現在沒空。\n");
    if( query_temp("wall_broken") ) return notify_fail("冰牆早就碎了一地。\n");
    if( me->query_temp("yonghe_fire") < time() ) {
        me->delete_temp("yonghe_fire");
        write("你一掌打在冰牆之上﹐內力卻被冰牆的陰寒之氣反彈。\n");   // 舊站原句
        message("vision", me->name() + "一掌打在冰牆之上﹐又縮回手來直甩。\n", this_object(), me);
        return 1;
    }
    set_temp("wall_broken", 1);
    set("detail/冰牆", WALL_BROKEN);
    message_vision("$N運起一身熱氣﹐一掌拍在冰牆的裂縫上﹐冰牆喀喇一聲碎成了好幾塊。\n", me);
    beast = new(YONGHE);
    beast->move(this_object());
    beast->burst_out();
    return 1;
}

void reset()
{
    ::reset();
    if( query_temp("wall_broken") && !yonghe_alive() ) {
        delete_temp("wall_broken");
        set("detail/冰牆", WALL_WHOLE);
    }
}

void create()
{
    set("short", "甲子峰頂洞");
    set("long", @LONG
你幾經辛苦﹐終於進了這個山洞﹐也可以暫時鬆一口氣。你觀察了一下這個山洞﹐發現洞中已經凍得結冰﹐洞壁上起了一層厚厚的冰牆。你正在讚嘆造化之奇的時候﹐卻突然驚覺冰牆之後有一對血紅的雙眼正看著你﹐你不覺嚇了一跳。寒氣一吹﹐你奇寒刺骨﹐越發不願留在這兒了﹐還是快快離開吧。
LONG
    );
    set("exits", ([
        "out" : __DIR__"peak_zi",
    ]));
    set("detail/冰牆", WALL_WHOLE);
    set("map/area", "六甲山");
    set("map/layer", "峰頂");
    setup();
}
