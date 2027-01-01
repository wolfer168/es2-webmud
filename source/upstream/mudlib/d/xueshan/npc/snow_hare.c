// /d/xueshan/npc/snow_hare.c — 雪山的野獸：雪兔。野獸強度 1，給剛學解牲技巧的人練手。
// 設計：專案設計頁 snowmt/design/index.html；區域文件 docs/AREA_XUESHAN.md（使用者定案，2027-01-01）。

#include <npc.h>

void create()
{
    set_name("雪兔", ({ "snow hare", "snow", "hare" }));
    set_race("beast");
    set_class("commoner");
    set_level(1);
    set("long", "一隻通身雪白的野兔，只有耳尖一點黑，伏在雪地裡幾乎瞧不出來，一有動靜就豎起耳朵。\n");
    set("unit", "隻");
    set("beast_actions", ({
        ([ "action": "$N後腿一蹬﹐狠狠踹向$n的$l", "damage_type": "瘀傷" ]),
        ([ "action": "$N竄上來朝$n的$l咬了一口", "damage_type": "咬傷" ]),
    }));
    set_beast(1);
    setup();
}
