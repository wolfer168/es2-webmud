/* CUSTOM GHOST NPC: 小雨坊（舊站〈各種鬼魂〉，reference/es2_records/es2tips/2014-02-05-各種鬼魂-Ghosts.txt）
 * 全地圖鬼魂擴充（使用者指示，2026-12-28）：各區每 20 間房一隻，設計頁 docs/GHOST_PLACEMENT.md。
 */
inherit "/d/npc/ghost/std_ghost";

void create()
{
    set_name("小雨坊", ({ "kosamebou" }));
    set("long",
        "一個長得十分可愛的小孩的鬼魂﹐不知道為甚麼﹐他身上破破爛爛的\n"
        "衣服總是濕淋淋的。\n");
    set("ghost_chat", ({
        "小雨坊怔怔地對著天空發起呆來。\n",
        "小雨坊低聲問道：「我的衣服怎麼不會乾呢﹖」\n",
    }));
    setup_ghost(30, 20);
}
