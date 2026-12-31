"""物品敘述的排版與房間一致（使用者指示，2026-12-31）。

look 物品（裝備、武器、道具）時，cmds/std/look.c 的 format_item_long() 把敘述照房間的排版重排：
一整段、每行寬 70、段首空四格、收尾標點不放行首；原本手動斷的行接回去。
書信、地圖、詩句、指令表、留言板這類要保留原排版的物品設 preformatted_long，照原文顯示。
"""
from pathlib import Path
import re

MUD = Path(__file__).resolve().parents[1] / 'source/upstream/mudlib'
LOOK = MUD / 'cmds/std/look.c'

# 要保留原排版的物品（2026-12-31 盤點）
PREFORMATTED = [
    'adm/obj/mailbox.c',
    'custom/home/obj/bed.c',
    'custom/home/obj/storage_chest.c',
    'custom/home/obj/development_board.c',
    'd/swaylan/obj/gamble_table.c',
    'd/snow/npc/obj/note.c',
    'd/npc/obj/sister_letter.c',
    'd/chin/npc/obj/letter.c',
    'd/pingyang/obj/secret_letter.c',
    'd/ziyan/npc/obj/wyvern_axe.c',
    'obj/alchemist/heat_furnace.c',
    'obj/obj/firework.c',
]

# 地圖框線字、表格：出現在敘述裡就一定要保留原排版
LAYOUT_CHARS = re.compile('[│─╭╮╰╯┌┐└┘├┤]')
LONG_HEREDOC = re.compile(r'set\(\s*"long"\s*,\s*@(\w+)\n(.*?)\n\1', re.S)


def test_look_formats_item_long_like_room():
    s = LOOK.read_text(encoding='utf-8')
    assert 'string format_item_long' in s
    assert 'start_more_if_needed (format_item_long (obj))' in s
    # 與房間（std/room.c 的 cjk_wrap(long, 70, 0, 4)）同一套：寬 70、段首空四格
    assert 'item_desc_wrap_width = 70' in s
    assert '"    " + cjk_wrap ($1, item_desc_wrap_width, 0, 4)' in s
    assert 'query ("preformatted_long")' in s
    # 留言板認共用程式，不靠標記（不必重開遊戲重載留言板）
    assert 'inherits (BULLETIN_BOARD, obj)' in s
    room = (MUD / 'std/room.c').read_text(encoding='utf-8')
    assert 'cjk_wrap (query ("long"), room_desc_wrap_width, 0, 4)' in room


def test_identify_uses_same_format():
    s = (MUD / 'cmds/std/identify.c').read_text(encoding='utf-8')
    assert '"/cmds/std/look"->format_item_long(ob)' in s


def test_preformatted_items_marked():
    for rel in PREFORMATTED:
        s = (MUD / rel).read_text(encoding='utf-8')
        assert 'set("preformatted_long", 1);' in s, rel


def test_layout_text_is_preformatted():
    """敘述裡有空行或框線字（地圖、書信、表格）的物品，一定要設 preformatted_long。"""
    bad = []
    for p in MUD.rglob('*.c'):
        rel = p.relative_to(MUD).as_posix()
        if rel.startswith(('log/', 'data/')):
            continue
        s = p.read_text(encoding='utf-8', errors='replace')
        # 房間與人物另有自己的排版，不在這項檢查
        if re.search(r'^\s*inherit\s+(ROOM|INN|BANK|HOCKSHOP|NPC|HUMANOID|F_VILLAGER|F_FIGHTER|F_VENDOR|F_BANDIT|F_SOLDIER)\b', s, re.M) \
                or 'set_race(' in s:
            continue
        for m in LONG_HEREDOC.finditer(s):
            body = m.group(2)
            if ('\n\n' in body.strip('\n') or LAYOUT_CHARS.search(body)) and 'preformatted_long' not in s:
                bad.append(rel)
    assert not bad, '這些物品的敘述要保留排版，請加 set("preformatted_long", 1)：' + ', '.join(bad)
