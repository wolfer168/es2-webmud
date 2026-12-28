/* CUSTOM GHOST NPC: 淘氣鬼（舊站〈各種鬼魂〉，reference/es2_records/es2tips/2014-02-05-各種鬼魂-Ghosts.txt）
 * 全地圖鬼魂擴充（使用者指示，2026-12-28）：各區每 20 間房一隻，設計頁 docs/GHOST_PLACEMENT.md。
 */
inherit "/d/npc/ghost/std_ghost";

void create()
{
    set_name("淘氣鬼", ({ "poltergeist" }));
    set("long",
        "一個小男孩的鬼魂﹐似乎並沒有意識到自己已經死去了﹐仍然無憂無慮\n"
        "的在人間玩耍。\n");
    set("ghost_chat", ({
        "淘氣鬼正頑皮的看著你。\n",
        "淘氣鬼一溜煙跑開﹐又回過頭來朝你扮了個鬼臉。\n",
    }));
    setup_ghost(30, 20);
}
