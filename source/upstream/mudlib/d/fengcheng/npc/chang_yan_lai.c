// /d/fengcheng/npc/chang_yan_lai.c — 風城 NPC：冷梅莊弟子 張雁來（J10 青雲觀）。
//
// 舊站人物：冷梅莊弟子 張雁來(Zhang yan lai)。裝備由使用者指定（2026-12-27）：落楓劍、血刃、生鐵護甲、真元戰袍。
// 身世見 docs/世界觀與年表.md 智賢八年：父親張雲梵為護好友東方孤冥戰死，東方孤冥把他送進冷梅莊學藝。
// 強度約為楊子陵（武者 45 級、A）的 120%（使用者指示，2026-12-27）：武者 54 級、A，
// 門派技能由系統依等級自動補上（寒梅心法、冷梅劍法、傲梅暗劍訣等，見 docs/CUSTOM_NPC_SKILL.md）。

#include <npc.h>
inherit F_FIGHTER;

void create()
{
    seteuid(getuid());
    set_name("張雁來", ({ "chang yan lai", "chang", "yan lai", "yan", "lai" }));
    set_race("human");
    set_class("fighter");
    set_level(54);
    set("title", "冷梅莊一代弟子");
    set("gender", "male");
    set("age", 36);
    set("long", @LONG
張雁來生得眉目清朗，腰間懸著一柄長劍。他父親張雲梵當年為護好友東方孤冥而死，東方孤冥便將年幼的他送進冷梅莊學藝。這些年他劍上的火候已然不淺，舊事卻始終放不下。每回來到風城，他總要先上青雲觀替亡父上一炷香，再去客棧拜見東方伯伯。
LONG
    );
    // 約 5～7 tick 說一句（每 tick 16% 機率）。
    set("chat_chance", 15);
    set("chat_msg", ({
        (: command, "emote 在香爐前站了許久，伸手把爐中將盡的殘香扶正。" :),
        (: command, "emote 按著劍柄望向山下的風城，眉間隱隱壓著心事。" :),
        (: command, "say 東方伯伯總說家父那條命是他欠下的，這話我聽了許多年，從來沒怪過他。" :),
    }));
    set("custom_faction", "fighter.lunmay");   // 門派記號（docs/CUSTOM_NPC_SKILL.md）
    set_power("A");
    setup();
    carry_object("/d/fengcheng/npc/obj/sword_of_falling_maple")->wield();   // 落楓劍
    carry_object("/d/fengcheng/npc/obj/cruel_dagger")->wield();   // 血刃（左手），施展傲梅暗劍訣
    carry_object("/d/fengcheng/npc/obj/cast_iron_armor")->wear();   // 生鐵護甲
    carry_object("/d/npc/obj/force_cloth")->wear();   // 真元戰袍
}
