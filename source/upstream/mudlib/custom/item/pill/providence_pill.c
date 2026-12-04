// 造化丹：巫師獎勵丹藥（使用者設計，2026-12-04）。
// 服下後憑機緣：40% 氣 +10、30% 精 +20、30% 神 +10（恢復，與一般丹藥相同的補法）。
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
		me->heal_stat("kee", 10);
		me->supplement_stat("kee", 10);
	} else if( roll < 70 ) {
		me->heal_stat("gin", 20);
		me->supplement_stat("gin", 20);
	} else {
		me->heal_stat("sen", 10);
		me->supplement_stat("sen", 10);
	}
	tell_object(me, "你感到一股清涼氣息自丹田流淌全身。\n");
	add_amount(-1);

	return 1;
}
