/* CUSTOM GHOST NPC: 天井嘗（舊站〈各種鬼魂〉，reference/es2_records/es2tips/2014-02-05-各種鬼魂-Ghosts.txt）
 * 全地圖鬼魂擴充（使用者指示，2026-12-28）：各區每 15 間房一隻，設計頁 docs/GHOST_PLACEMENT.md。
 */
inherit "/d/npc/ghost/std_ghost";

void create()
{
    set_name("天井嘗", ({ "tennjyouname" }));
    set("long",
        "一個跟屋內樑柱一樣高的鬼魂﹐長得也瘦瘦的﹐看起來真的跟柱子差不多。\n");
    set("ghost_chat", ({
        "天井嘗伸出一條長舌頭﹐慢慢舔著樑上的積灰。\n",
        "天井嘗彎著腰往前走﹐腦袋還是咚的一聲撞上了屋樑。\n",
    }));
    setup_ghost(80, 25);
}
