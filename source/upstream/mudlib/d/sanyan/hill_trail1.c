// /d/sanyan/hill_trail1.c — 三煙谷：山徑。敘述：新寫。
// 設計：專案設計頁 sanyan/design/index.html（使用者確認，2027-01-02）；區域文件 docs/AREA_SANYAN.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "山徑");
    set("long", @LONG
一條羊腸小徑從谷底斜斜往上，貼著山腰繞出煙霧，腳下的土色由黃轉褐，總算有些青草冒了出來。路旁倒著一根半朽的木樁，上頭依稀刻著個「驛」字，想來從前這條路上也是有官差往來的。
LONG
    );
    set("exits", ([
        "southwest" : "/d/sanyan/valley_bottom",
        "north" : "/d/sanyan/hill_trail2",
    ]));
    set("detail/木樁", "半朽的木樁倒在路旁﹐上頭刻著一個「驛」字﹐想來是從前指路用的樁子。");
    set("outdoors", "sanyan");
    set("map/area", "三煙谷");
    setup();
    replace_program(ROOM);
}
