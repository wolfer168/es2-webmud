/* CUSTOM GHOST NPC: 長壁（舊站〈各種鬼魂〉，reference/es2_records/es2tips/2014-02-05-各種鬼魂-Ghosts.txt）
 * 龍安妖塔每層放 1～2 隻舊站的鬼（使用者指示，2026-12-30），放在妖塔七層；docs/AREA_LONGAN.md。
 */
inherit "/d/npc/ghost/std_ghost";

void create()
{
    set_name("長壁", ({ "osakabe" }));
    set("long",
        "一個飄浮在空中的骨灰盒﹖不僅如此﹐骨灰盒的正面還有一張老人\n"
        "的臉﹗據說長壁生氣的時候﹐會利用骨灰盒內的骨灰幻化出人的身\n"
        "體﹗\n");
    set("ghost_chat", ({
        "長壁的盒蓋喀喀地開闔﹐飄出一縷灰白的骨灰。\n",
        "長壁那張老臉皺成一團﹐沙啞地說道：「誰....又來吵老夫....」\n",
    }));
    setup_ghost(50, 40);
}
