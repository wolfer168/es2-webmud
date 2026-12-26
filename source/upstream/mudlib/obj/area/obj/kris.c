// kris.c

#include <weapon.h>

inherit F_BLADE;

void create()
{
	set_name("短刀", ({ "kris", "blade" }) );
	set_weight(4000);
	setup_blade(1, 17, 40, 1);

	if( !clonep() ) {
		set("wield_as", ({ "blade", "secondhand blade" }));
		set("unit", "把");
		set("value",600);
		set("long", "這是一種適合近身肉搏戰的短刀﹐刃長只有七寸﹐刀柄向內彎曲。\n");
		set("rigidity", 22);
	}
	setup();
	// 武器附加屬性：每把新產生的武器擲一次前綴／後綴（adm/daemons/enhanced.c）。
	if( clonep() ) ENHANCE_D->roll_affix(this_object());
}

// 附加屬性已在產生時決定，NPC 帶著時不再另外強化。
void varify_template(object owner) { }
