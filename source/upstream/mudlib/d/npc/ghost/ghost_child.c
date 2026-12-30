/* CUSTOM GHOST NPC: 小女孩（Ghost child，舊站羅城的鬼），在羅城荒宅（d/luocheng/manor.c）。
 * 她就是雍和任務的「霜兒」，賣藥老人老黃的孫女（使用者確認，2026-12-30）。
 * 有人說到「霜兒」，她就說出那晚井邊的紅眼睛，叫人去藥鋪找爺爺（雍和任務第一步，
 * 共用流程見 /d/luocheng/npc/yonghe_quest.h）。看不見鬼的人也聽得到她說話。
 * 設 no_capture，收魂傘收不走她。區域文件見 docs/AREA_LUOCHENG.md。 */
inherit "/d/npc/ghost/std_ghost";

#define TICK    2
#include "/d/luocheng/npc/yonghe_quest.h"

void create()
{
    set_name("小女孩", ({ "ghost child", "child" }));
    set("long",
        "一個梳著兩條小辮子的小女孩﹐蹲在牆角低著頭﹐看不清她的臉﹐\n"
        "身子淡得像一層霧﹐風一吹就跟著晃。\n");
    set("ghost_chat", ({
        "小女孩蹲在牆角﹐小聲地哭著。\n",
        "小女孩抽抽噎噎地說道﹕娘 ... 我的娃娃呢 ...\n",
        "小女孩抬頭往井口看了一眼﹐又趕緊把頭埋回膝蓋裡。\n",
    }));
    set("no_capture", 1);
    setup_ghost(30, 20);
    delete("chat_msg");   // 不四處亂飄，一直待在荒宅
    set("chat_msg", ({ (: ghost_say :) }));
}

void relay_say(object who, string msg)
{
    if( !userp(who) || !yh_has(msg, "霜兒") || yh_busy(who) ) return;
    yh_set_stage(who, 1);
    yh_start_lines(who, ({
        ({ "hik", "$N的肩膀一抖﹐慢慢抬起頭來。", 1 }),
        ({ "hik", "$N細聲說道﹕誰 ... 誰在叫霜兒 ...", 1 }),
        ({ "hik", "$N細聲說道﹕那天晚上 ... 井邊有一對紅紅的眼睛 ...", 1 }),
        ({ "hik", "$N細聲說道﹕娘把霜兒塞到床底下 ... 叫霜兒別出聲 ...", 1 }),
        ({ "hik", "$N細聲說道﹕爺爺在藥鋪 ... 你跟爺爺說 ... 霜兒沒有哭 ...", 1 }),
        ({ "hik", "$N又把頭埋回膝蓋裡﹐身子淡得幾乎看不見了。", 0 }),
    }));
}
