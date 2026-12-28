/* CUSTOM GHOST NPC: 冤魂（舊站〈各種鬼魂〉，reference/es2_records/es2tips/2014-02-05-各種鬼魂-Ghosts.txt）
 * 全地圖鬼魂擴充（使用者指示，2026-12-28）：各區每 20 間房一隻，設計頁 docs/GHOST_PLACEMENT.md。
 */
inherit "/d/npc/ghost/std_ghost";

void create()
{
    set_name("冤魂", ({ "ghost of hate", "ghost" }));
    set("long",
        "因為受到冤屈而死的人的鬼魂﹐不肯投胎﹐四處遊蕩。\n"
        "這類鬼很少傷害無辜的人。\n");
    set("ghost_chat", ({
        "冤魂垂著頭﹐嘴裡翻來覆去唸著一個人的名字。\n",
        "冤魂幽幽說道：「我沒有....我真的沒有....」\n",
    }));
    setup_ghost(60, 30);
}
