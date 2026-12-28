// /d/wele/gate.c — 白象寺：山門。敘述新寫（使用者確認，2026-12-24）。
// 山門：非白象寺弟子要先捐香火錢（給老和尚 100 silver）才放進寺。
// 區域文件見 docs/AREA_WELE.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "山門");
    set("long", @LONG
山坡上立著三間石砌牌坊，正中一方黑底金字的匾額寫著「敕建白象寺」，筆力沉雄。門旁一塊半人高的青石磨得平滑，上頭刻著「解劍」二字。一位老和尚守在門邊，香客經過時，多半會往他身旁的功德箱裡添上幾文香火錢。
LONG
    );
    set("exits", ([
        "north" : __DIR__"path",
        "south" : __DIR__"tianwang",
    ]));
    set("objects", ([
        __DIR__"npc/old_bonze" : 1,
        "/d/npc/ghost/wandering_soul" : 1,
    ]));
    set("detail/解劍石", "青石上「解劍」二字刻得端正，只是寺規的提醒，進寺的人倒也不必真把兵刃留下。");
    set("detail/功德箱", "一只漆色斑駁的木箱，投錢的縫口被銅錢磨得發亮。不是白象寺弟子的香客，要先給老和尚一百兩銀子的香火錢 (give 100 silver to old bonze) 才進得了寺門。");
    set("map/area", "白象寺");
    setup();
}

// 非白象寺弟子要先捐香火錢才進得了寺（舊站規矩，使用者同意，2026-12-24）；老和尚不在就不攔。
int valid_leave(object me, string dir)
{
    object monk;

    if( dir == "south" && userp(me) && !wizardp(me)
    &&  me->query("custom_faction") != "bonze.wele"
    &&  !me->query_temp("wele/donated")
    &&  objectp(monk = present("old bonze", this_object())) && living(monk) ) {
        message_vision("$N合十攔在$n面前﹐目光往身旁的功德箱一瞥﹐微微一笑。\n", monk, me);
        return notify_fail("看來得先添些香火錢﹐才進得了寺門。\n");
    }
    return ::valid_leave(me, dir);
}
