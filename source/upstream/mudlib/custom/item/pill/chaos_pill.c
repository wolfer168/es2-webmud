// 混沌丹：巫師獎勵丹藥（使用者設計，2026-12-04）。
// 服下後隨機永久增加 1 點屬性：膂力、膽識、悟性、靈性、定力、機敏、根骨或慧根（八選一，機率均等）。
inherit COMBINED_ITEM;

void create()
{
	set_name("混沌丹", ({"pill of chaos", "chaos pill", "pill"}));
	if( !clonep() ) {
		set("unit", "些");
		set("long",
"萬物未分﹐效果不明﹐乃蘊含天地大造化之物。\n");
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
	string *attrs = ({ "str", "cor", "int", "spi", "cps", "dex", "con", "wis" });
	string *names = ({ "膂力", "膽識", "悟性", "靈性", "定力", "機敏", "根骨", "慧根" });
	int i = random(sizeof(attrs));

	message_vision("$N吞下一粒混沌丹。\n", me);
	if( !me->set_attr(attrs[i], me->query_attr(attrs[i], 1) + 1) ) {
		tell_object(me, "你感到一股溫潤氣息包裹全身，卻沒有什麼變化。\n");
	} else {
		tell_object(me, "你感到一股溫潤氣息包裹全身，你的" + names[i] + "提高了。\n");
	}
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
