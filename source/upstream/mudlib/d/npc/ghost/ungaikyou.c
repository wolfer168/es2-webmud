/* CUSTOM GHOST NPC: 雲外鏡（舊站〈各種鬼魂〉，reference/es2_records/es2tips/2014-02-05-各種鬼魂-Ghosts.txt）
 * 全地圖鬼魂擴充（使用者指示，2026-12-28）：各區每 20 間房一隻，設計頁 docs/GHOST_PLACEMENT.md。
 */
inherit "/d/npc/ghost/std_ghost";

void create()
{
    set_name("雲外鏡", ({ "ungaikyou" }));
    set("long",
        "一個身體若有若無的鬼魂﹐她的臉....好像是面鏡子噢。\n");
    set("ghost_chat", ({
        "雲外鏡飄到你面前﹐你在她臉上看見了自己的模樣。\n",
        "雲外鏡的臉上起了一陣漣漪﹐映出來的人影一下子全糊了。\n",
    }));
    setup_ghost(60, 40);
}
