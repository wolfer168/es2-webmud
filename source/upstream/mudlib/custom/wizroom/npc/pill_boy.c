// pill_boy.c：巫師公會的丹藥童子，販賣巫師獎勵丹藥（造化丹、混沌丹）。
// 使用者指示 2026-12-04：在 /adm/guild/guildhall 設 NPC 販賣 pill；
// 丹藥由巫師送給玩家，玩家拿到後不能丟棄、不能送人（見 custom/item/pill/）。

#include <npc.h>

inherit F_VILLAGER;
inherit F_VENDOR;

void create()
{
	set_name("丹藥童子", ({ "pill boy", "boy" }));
	set_race("human");
	set_class("commoner");
	set_level(1);

	set("age", 14);
	set("no_fight", 1);
	set("long",
		"一個梳著雙髻的童子﹐懷裡抱著一只藥箱﹐箱裡整整齊齊擺著幾排丹藥。\n"
		"他專門替巫師們準備賞給玩家的丹藥。\n");

	set("merchandise", ([
		"/custom/item/pill/providence_pill" : 20,
		"/custom/item/pill/chaos_pill" : 20,
	]));

	setup();
}

void init()
{
	::init();
	add_action("do_vendor_list", "list");
}
