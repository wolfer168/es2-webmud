// /d/chin/npc/secret_taoist.c — 青邪宮 NPC：紫衣道人（Secret taoist），八穴鬼徑第六關盲俞室。設計：docs/AREA_CHIN.md、docs/maps/八穴鬼徑與NPC.xlsx（使用者，2026-12-10）。
inherit "/custom/legacy_npc/legacy_npc";

void create()
{
    seteuid(getuid());
    set_name("紫衣道人", ({ "secret taoist", "secret", "taoist" }));
    set_race("human");
    set_class("taoist");
    set_level(60);
    set("gender", "male");
    set("age", 55);
    set("long", "一位身披紫衣的道人，盤坐在小圓茶几旁，雙目半閉，任由心字香的煙縷繞著他打轉。他神情悠閒得近乎慵懶，可那隻擱在劍套上的手，從頭到尾都沒有離開過。\n");
    set("custom_faction", "taoist.freeze");
    set("chat_chance_combat", 30);
    set("chat_msg_combat", ({
        (: command, "cast 1" :),
        (: command, "cast 2" :),
        (: command, "cast 3" :),
    }));
    set_power("S");
    setup();
    carry_object("/d/npc/obj/peachwood_sword")->wield();   // 桃木劍
    carry_object("/custom/armor/cloth/taoist_robe")->wear();   // 道袍
}
