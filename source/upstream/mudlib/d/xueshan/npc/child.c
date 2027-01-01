// /d/xueshan/npc/child.c — 雪嶺村 NPC：小孩（Child）。舊站小屋裡有一個小孩，敘述新寫。
// 設計：專案設計頁 snowmt/design/index.html；區域文件 docs/AREA_XUESHAN.md（使用者定案，2027-01-01）。

#include <npc.h>

inherit F_VILLAGER;

void create()
{
    set_name("小孩", ({ "child" }));
    set_race("human");
    set_class("commoner");
    set_level(1);
    set("age", 8);
    set("long", "一個裹著厚棉衣的小男孩，臉蛋凍得紅通通的，蹲在火塘邊烤手，一雙眼睛好奇地打量著外地來的客人。\n");
    set("chat_chance", 5);
    set("chat_msg", ({
        (: command, "emote 把凍紅的小手湊到火邊，搓了又搓。" :),
        (: command, "say 俺爹說山上有白毛的大蛇，比水桶還粗呢。" :),
        (: command, "emote 偷偷捏了一團雪，朝門外丟了出去。" :),
    }));
    set_power("C");
    setup();
    carry_money("coin", 3);
}
