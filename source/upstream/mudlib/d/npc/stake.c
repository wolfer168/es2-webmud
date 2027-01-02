// /d/npc/stake.c — 練武木樁假人（不還手、不會被打壞）：武威軍營校場東、靈雲觀練功場共用。
#include <ansi.h>
inherit "/feature/npc/dummy";

void create()
{
    set_name("木樁假人", ({ "wooden stake", "stake" }));
    set_race("human");
    set_class("commoner");
    set_level(20);
    set("long", "這是一具裹著草繩的木樁假人，樁身被刀槍戳砍得坑坑窪窪，有的已經換過好幾回。它牢牢釘在地上，不會還手，也不會因操練而損壞，正適合反覆磨練基本招式。\n");
    setup();
}
