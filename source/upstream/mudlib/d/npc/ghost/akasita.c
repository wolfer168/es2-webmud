/* CUSTOM GHOST NPC: 赤舌（舊站〈各種鬼魂〉，reference/es2_records/es2tips/2014-02-05-各種鬼魂-Ghosts.txt）
 * 龍安妖塔每層放 1～2 隻舊站的鬼（使用者指示，2026-12-30），放在妖塔一層血池；docs/AREA_LONGAN.md。
 */
inherit "/d/npc/ghost/std_ghost";

void create()
{
    set_name("赤舌", ({ "akasita" }));
    set("long",
        "一個飄浮在空中的死人頭﹐碗口大的嘴巴裡伸出一條長長的舌頭﹐\n"
        "如果被舔到﹐一定很惡心。\n");
    set("ghost_chat", ({
        "赤舌伸長了舌頭﹐在地上的血漬裡舔了又舔。\n",
        "赤舌咂著嘴﹐含含糊糊地說道：「好....甜....」\n",
    }));
    setup_ghost(30, 20);
}
