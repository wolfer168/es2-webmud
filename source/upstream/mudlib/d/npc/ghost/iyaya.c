/* CUSTOM GHOST NPC: 否哉（舊站〈各種鬼魂〉，reference/es2_records/es2tips/2014-02-05-各種鬼魂-Ghosts.txt）
 * 全地圖鬼魂擴充（使用者指示，2026-12-28）：各區每 15 間房一隻，設計頁 docs/GHOST_PLACEMENT.md。
 */
inherit "/d/npc/ghost/std_ghost";

void create()
{
    set_name("否哉", ({ "iyaya" }));
    set("long",
        "一個身材誘人的清秀女鬼﹐可是她右臉之上又生一頭﹐狀若豬頭﹐\n"
        "奇醜無比。\n");
    set("ghost_chat", ({
        "否哉嬌聲說道：「你好帥啊﹐留下來陪奴家吧～～」\n",
        "否哉側過身子﹐只把好看的那半邊臉朝著你。\n",
    }));
    setup_ghost(50, 30);
}
