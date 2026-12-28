/* CUSTOM GHOST NPC: 小女孩（Ghost child，舊站羅城的鬼），在羅城荒宅（d/luocheng/manor.c）。
 * 推測她就是舊站雍和任務關鍵字裡的「霜兒」；雍和任務等龍安做好再一起做，
 * 所以先設 no_capture，收魂傘收不走她。區域文件見 docs/AREA_LUOCHENG.md。 */
inherit "/d/npc/ghost/std_ghost";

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
