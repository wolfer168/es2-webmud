// /d/rongfu/hero_tower.c — 榮府：英雄樓。敘述：新寫。
// 設計：專案設計頁 rongfu/design/index.html（使用者確認，2027-01-02）；區域文件 docs/AREA_RONGFU.md。

#include <room.h>

inherit ROOM;

void create()
{
    set("short", "英雄樓");
    set("long", @LONG
一座三層木樓拔地而起，樓前旗桿上一面杏黃大旗繡著「英雄」二字。樓內擺著十幾張八仙桌，酒罈沿牆堆得老高，酒氣、肉香與江湖人的高聲談笑攪成一片。榮府廣邀天下豪傑，凡持帖而來的，都在此樓奉為上賓。
LONG
    );
    set("exits", ([
        "east" : "/d/rongfu/west_corridor",
    ]));
    set("objects", ([
        "/d/rongfu/npc/ro_uen_fei" : 1,
        "/d/rongfu/npc/bold_guest" : 1,
    ]));
    set("map/area", "榮府");
    setup();
    replace_program(ROOM);
}
