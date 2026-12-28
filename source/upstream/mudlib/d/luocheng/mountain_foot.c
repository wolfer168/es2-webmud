// /d/luocheng/mountain_foot.c — 羅城（六甲山）：六甲山腳。敘述：新寫。
// 區域文件見 docs/AREA_LUOCHENG.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "六甲山腳");
    set("long", @LONG
山腳下立著一塊半人高的石碑﹐刻著「六甲山」三個大字﹐底下的小字講的是六丁六甲奉命起山的故事﹐大半已被苔蘚蓋住。山勢從這裡陡然拔起﹐一條石級彎彎曲曲地往上爬﹐隱沒在亂石與松影之間。
LONG
    );
    set("exits", ([
        "southwest" : __DIR__"east_gate",
        "northup" : __DIR__"mountain_path",
    ]));
    set("detail/石碑", "石碑上的小字說﹐當年六丁六甲奉天帝之命為羅城起山做險﹐六甲各不相讓﹐這才有了高高低低的六座峰。");
    set("map/area", "六甲山");
    setup();
    replace_program(ROOM);
}
