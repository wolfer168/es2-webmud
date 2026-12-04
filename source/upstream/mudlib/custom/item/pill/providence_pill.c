// 造化丹：巫師獎勵丹藥（使用者設計，2026-12-04）。
// 服下後憑機緣，永久提高上限：40% 氣 +10、30% 精 +20、30% 神 +10（使用者定案，2026-12-04）。
inherit COMBINED_ITEM;

void create()
{
	set_name("造化丹", ({"pill of providence", "providence pill", "pill"}));
	if( !clonep() ) {
		set("unit", "些");
		set("long",
"蘊含天地造化之氣的丹藥﹐服下後全憑個人機緣獲得不同的加成。\n");
		set("base_unit", "粒");
		set("base_value", 1000);
		set("base_weight", 5);
		set("no_pawn", 1);
	}
	set_amount(1);
	setup();
}

int stuff_ob(object me)
{
	int roll = random(100);

	message_vision("$N吞下一粒造化丹。\n", me);
	if( roll < 40 ) {
		me->set_stat_maximum("kee", me->query_stat_maximum("kee") + 10);
	} else if( roll < 70 ) {
		me->set_stat_maximum("gin", me->query_stat_maximum("gin") + 20);
	} else {
		me->set_stat_maximum("sen", me->query_stat_maximum("sen") + 10);
	}
	tell_object(me, "你感到一股清涼氣息自丹田流淌全身。\n");
	add_amount(-1);

	return 1;
}

// 巫師可以把丹藥交給玩家，但玩家拿到後不能丟棄、不能送人（使用者指示，2026-12-04）。
// give / drop 都靠 no_drop 擋；巫師與 NPC 身上的不設，這樣巫師才送得出去，
// 一進到玩家身上才設上。
varargs int move(mixed dest, int silent)
{
	object env;

	if( !::move(dest, silent) ) return 0;
	env = environment();
	if( objectp(env) && userp(env) && !wizardp(env) )
		set("no_drop", "這是巫師所賜的丹藥，不能丟棄，也不能送人。\n");
	else
		delete("no_drop");
	return 1;
}
