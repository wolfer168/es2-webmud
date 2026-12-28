// /d/luocheng/post_house.c — 羅城：廢棄驛館。敘述：新寫。
// 區域文件見 docs/AREA_LUOCHENG.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "廢棄驛館");
    set("long", @LONG
官道旁的驛站早已沒人看守﹐馬廄裡的石槽乾裂見底﹐草料爛成一攤黑泥。門口的告示板上還釘著一張官府文告﹐寫著羅城疫氣未清、往來行旅一律繞道﹐紙角給蟲蛀得只剩半截。屋裡空蕩蕩的﹐連張凳子都沒留下。
LONG
    );
    set("exits", ([
        "west" : __DIR__"burning_pit",
    ]));
    set("detail/文告", "文告上寫著羅城疫氣未清﹐往來行旅一律繞道﹐底下蓋著縣衙的大印﹐年月那一角給蟲蛀掉了。");
    set("map/area", "羅城");
    setup();
    replace_program(ROOM);
}
