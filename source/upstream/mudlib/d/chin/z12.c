// /d/chin/z12.c — 古牆內（Z12）。設計文件：docs/AREA_CHIN.md、docs/maps/青邪.xlsx；由 tools/build_chin_area.py 產生。

#include <room.h>

inherit ROOM;

void init()
{
    ::init();
    add_action("do_immerse", "immerse");
}

/* immerse 深綠色的霧氣：浸進霧裡，吃一點苦頭（損耗少許氣血）。
   廚燒七訣任務（2026-12-11）：霧氣入體的人身上留下記號 chin/green_mist（離線消失），
   帶著這個記號到綠沼（J48）touch 綠沼，才引得出鬼臉蟾。 */
int do_immerse(string arg)
{
    object me = this_player();

    if( arg != "深綠色的霧氣" && arg != "霧氣" ) return notify_fail("你要浸進什麼裡？\n");
    if( me->is_busy() || me->is_fighting() )
        return notify_fail("你現在沒有辦法這麼做。\n");
    tell_object(me, "你緩緩走向古牆邊，將自己整個人浸在濃厚的深綠霧息中！\n"
        "你突然一聲慘叫，綠色霧氣像蛇一般竄進你的胸口！！！\n");
    message("vision", me->name() + "緩緩走向古牆邊，將自己整個人浸進了深綠色的霧氣中，隨即發出一聲慘叫！\n", this_object(), ({ me }));
    me->receive_damage(5 + random(10));
    me->set_temp("chin/green_mist", 1);
    return 1;
}


void create()
{
    set("short", "古牆內");
    set("long", @LONG
一股極為噁心的青霉味從古牆的深處傳了過來，刺激著你每個不安的毛孔。你緊緊摀住自己的鼻子，仔細地觀察四周……竟驚奇地發現古牆更為深入的黑暗裡凝聚著一團深綠色的霧氣！
LONG
    );
    set("detail/深綠色的霧氣", "一團濃稠狀的霧氣，若你膽大一點，可以試著將自己浸 (immerse) 下去……");
    set("detail/霧氣", "一團濃稠狀的霧氣，若你膽大一點，可以試著將自己浸 (immerse) 下去……");
    set("exits", ([
        "out" : __DIR__"z14",
    ]));
    set("objects", ([
        "/d/npc/ghost/mountain_sprite" : 1,
    ]));
    set("map/area", "青邪宮");
    set("map/layer", "地下");
    setup();
}
