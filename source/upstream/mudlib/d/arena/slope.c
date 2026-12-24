// /d/arena/slope.c — 武威營擂台：看台坡下。敘述：新寫（使用者確認，2026-12-19；2026-12-22 改成營寨柵門）。
// 區域文件見 docs/AREA_ARENA.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "看台坡下");
    set("long", @LONG
小路到這裡豁然開朗，眼前是一片平整的空地。空地南側圍起一圈木柵營寨，柵門敞開，門楣兩旁插著幾面大旗，旗上繡著斗大的「武」字。營寨裡搭著一座木造看台，不時傳來兵刃交擊與喝采叫好的聲音，看來擂台上正打得熱鬧。
LONG
    );
    set("exits", ([
        "west" : __DIR__"path",
        "camp" : __DIR__"stand",     // 進營寨到小看台（使用者指示，2026-12-22，原本 southup）
    ]));
    set("detail/柵門", "柵門敞開著，門內就是擂台的看台，看樣子可以進營 (camp) 去瞧瞧。");
    set("map/area", "喬陰東郊");
    setup();
    replace_program(ROOM);
}
