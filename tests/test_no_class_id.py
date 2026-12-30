"""武器防具不加物品類別的 ID（使用者指示，2026-12-29，見 CLAUDE.md「ID 要列齊、不加外來字」）。

12-25 以前原本就有類別 ID 的舊裝備列在 KEPT，保留不動；新做的裝備不可以再加。
"""
from pathlib import Path
import re

MUD = Path(__file__).resolve().parents[1] / "source/upstream/mudlib"
CLASS = set("sword blade axe dagger staff pike hammer whip needle armor cloth "
            "helmet necklace gloves ring belt legs boots".split())
SET_NAME = re.compile(r'set_name\(\s*(?:.+?),\s*(\(\{.*?\}\)|"[^"]*")\s*\)', re.S)

# 原本就有類別 ID 的裝備（12-25 之前的版本）。
KEPT = set("""
custom/armor/finger/dragon_tail_ring.c
custom/armor/finger/symbol_of_dao.c
custom/armor/finger/symbol_of_mao_shan.c
custom/armor/finger/topaz_symbol.c
custom/weapon/axe/grandaxe.c
custom/weapon/axe/hell_twibil.c
custom/weapon/blade/butterfly_kris.c
custom/weapon/blade/ceremonial_moon.c
custom/weapon/blade/fire_gods_wings.c
custom/weapon/blade/flame_weapon.c
custom/weapon/blade/flame_weapon_forged.c
custom/weapon/blade/grin_weapon.c
custom/weapon/dagger/fire_dragon_tooth.c
custom/weapon/pike/golden_beast_lance.c
custom/weapon/pike/huge_halberd.c
custom/weapon/pike/hydra_lance.c
custom/weapon/pike/iron_fork.c
d/longan/npc/obj/spear_of_slaying.c
d/longan/npc/obj/steel_short_spear.c
custom/weapon/pike/wraith_of_warlord.c
custom/weapon/staff/serpent_cane.c
custom/weapon/sword/black_shortsword.c
custom/weapon/sword/broadsword.c
custom/weapon/sword/storm_lords_feather.c
custom/weapon/whip/fishing_stick.c
d/chin/npc/obj/black_kris.c
d/chin/npc/obj/broadaxe.c
d/chin/npc/obj/god_cane.c
d/goat/npc/obj/dire_spike.c
d/graveyard/npc/obj/brass_zenstaff.c
d/npc/obj/steel_longsword.c
d/npc/obj/steelblade.c
d/npc/obj/zenstaff.c
d/oldpine/npc/obj/wither_zenstaff.c
d/qiaoyin/npc/obj/blackthorn.c
d/snow/npc/obj/broadsword.c
d/snowkeep/npc/obj/change_cane.c
d/snowkeep/npc/obj/ironsword.c
d/wele/npc/obj/monk_robe.c
d/wuwei/npc/obj/war_lance.c
obj/area/obj/bastardsword.c
obj/area/obj/broadaxe.c
obj/area/obj/broadsword.c
obj/area/obj/glaive.c
obj/area/obj/weirblade.c
obj/example/weapon/longsword.c
obj/example/weapon/shortsword.c
""".split())


def extra_class_ids():
    found = {}
    for f in MUD.rglob("*.c"):
        s = f.read_text(encoding="utf-8", errors="replace")
        if not re.search(r"wear_as|wield_as|setup_\w+_eq|setup_(armor|cloth|sword|blade|axe|dagger|staff|pike|blunt|whip|needle)", s):
            continue
        for m in SET_NAME.finditer(s):
            ids = re.findall(r'"([^"]*)"', m[1])
            extra = [i for i in ids[1:] if i in CLASS and i not in ids[0].split(" ")]
            if extra:
                found[str(f.relative_to(MUD))] = extra
    return found


def test_no_new_class_ids():
    bad = {k: v for k, v in extra_class_ids().items() if k not in KEPT}
    assert not bad, bad


def test_original_class_ids_kept():
    assert KEPT <= set(extra_class_ids())
