/* CUSTOM GHOST NPC: 火消婆（舊站〈各種鬼魂〉，reference/es2_records/es2tips/2014-02-05-各種鬼魂-Ghosts.txt）
 * 全地圖鬼魂擴充（使用者指示，2026-12-28）：各區每 15 間房一隻，設計頁 docs/GHOST_PLACEMENT.md。
 */
inherit "/d/npc/ghost/std_ghost";

void create()
{
    set_name("火消婆", ({ "hikesibaba" }));
    set("long",
        "一位花白頭髮的老婆婆的鬼魂﹐她身上散發出一股燒焦的味道。\n");
    set("ghost_chat", ({
        "火消婆佝僂著背﹐朝著空處一口一口地吹氣﹐像是要吹熄什麼。\n",
        "火消婆嘶啞地說道：「火....火....快滅了它....」\n",
    }));
    setup_ghost(40, 30);
}
