// /d/xueshan/npc/python.c — 雪山的野獸：千年白蟒（神秘洞穴）。野獸強度 7，看到人就攻擊。
// 舊站 es2_pal〈Quest--柳家拳法〉：雪山山頂推開石壁跌進神秘洞穴，殺千年白蟒得蛇膽，交給風城李儒。
// 設計頁見專案檔案 snowmt/design/index.html；區域文件 docs/AREA_XUESHAN.md。

#include <npc.h>

void create()
{
    seteuid(getuid());
    set_name("千年白蟒", ({ "python" }));
    set_race("beast");
    set_class("commoner");
    set_level(1);
    set("long", @LONG
一條通體雪白的巨蟒，盤踞在洞底的石堆上，身子比水桶還粗，鱗片在微光下泛著冷冷的銀光。牠吐著猩紅的信子，一雙眼睛直勾勾地盯著你，不知在這洞裡活了多少歲月。
LONG
    );
    set("unit", "條");
    set("beast_actions", ({
        ([ "action": "$N張開血盆大口﹐猛地朝$n的$l咬去", "damage_type": "咬傷" ]),
        ([ "action": "$N粗大的身軀一甩﹐蟒尾橫掃$n的$l", "damage_type": "瘀傷" ]),
        ([ "action": "$N身子一圈圈纏上來﹐死命勒向$n的$l", "damage_type": "內傷" ])
    }));
    // 野獸強度（1～10），數值見 daemon/race/beast.c。
    set_beast(7);
    set("attitude", "aggressive");   // 看到玩家就下殺手（戰鬥程式處理，見 combatd.c 的 start_aggressive）
    set("hunt_msg", "$N昂起頭來嘶嘶吐信﹐巨大的身軀一彈﹐朝$n竄了過來！");   // 記仇敘述（combatd.c hunt_msg，使用者確認，2027-01-02）
    setup();
    carry_object(__DIR__"obj/python_gall");
}
