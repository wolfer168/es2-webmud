// /d/wuwei/granary.c — 武威軍營：糧倉。房間敘述見 docs/AREA_WUWEI.md 第十節。

#include <room.h>
#include <ansi.h>
#include "/d/wuwei/wuwei.h"

inherit ROOM;

void create()
{
    set("short", "糧倉");
    set("long", @LONG
一排排高大的糧倉以夯土築成，門前鋪著防潮的石條。最靠裡的一座倉門半敞，簷下與牆面一片焦黑，地上散落著燒剩的麻袋與碎陶，空氣裡仍帶著淡淡的焦糊味。倉前的泥地被踩得亂七八糟，還留著幾個鞋印，一時還無人收拾。
LONG
    );
    set("exits", ([
        "east" : __DIR__"kitchen",
        "south" : __DIR__"stable",
    ]));
    set("map/area", "武威軍營");
    setup();
}

void init()
{
    ::init();
    add_action("do_search", "search");
}

// 任務三：進度 1 之後，火摺子與鞋印都找到，糧倉就查完了（進度 2）。
private void check_done(object who)
{
    if( who->query(GS_STAGE) == 1 && who->query(GS_FIRE) && who->query(GS_SHOE) ) {
        who->set(GS_STAGE, 2);
        tell_object(who, CYN "糧倉裡該看的都看過了，馬廄那邊還得走一趟。\n" NOR);
    }
}

// look 麻袋、look 鞋印：說明檔指示線索敘述能一行就一行，放不下就斷在讀起來順的地方，
// 所以這幾樣自己輸出，不走一般 detail 的自動換行。
varargs int do_look(object me, string arg)
{
    if( arg == "麻袋" || arg == "焦黑的麻袋" ) {
        write("焦黑的麻袋底下好像壓著什麼，翻找 (search) 一下也許有發現。\n");
        return 1;
    }
    if( arg == "鞋印" ) {
        write("鬆軟的泥地上留著幾個清晰的鞋印，鞋底是一道道橫紋，\n"
              "前掌還嵌著鐵釘的印子，步子又深又穩，像是常年扛重物的人。\n");
        if( me->query(GS_STAGE) == 1 && !me->query(GS_SHOE) ) {
            me->set(GS_SHOE, 1);
            check_done(me);
        }
        return 1;
    }
    return ::do_look(me, arg);
}

int do_search(string arg)
{
    object who = this_player(), stick;

    if( !arg || (arg != "麻袋" && arg != "焦黑的麻袋") ) return 0;
    if( who->query(GS_STAGE) != 1 || who->query(GS_FIRE) ) {
        write("你翻找了一下焦黑的麻袋，沒有再發現什麼。\n");
        return 1;
    }
    message_vision("$N蹲下身去，翻開了焦黑的麻袋。\n", who);
    write("麻袋底下壓著一支燒剩半截的火摺子。\n");
    stick = new("/d/wuwei/obj/fire_stick");
    if( !stick->move(who) ) stick->move(this_object());
    who->set(GS_FIRE, 1);
    check_done(who);
    return 1;
}
