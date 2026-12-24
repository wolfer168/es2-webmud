"""如意賭坊比大小（docs/GAMBLE_BIG_SMALL.md，使用者決定 2026-12-22）的靜態檢查。"""
from itertools import product
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[1]
MUD = ROOT / 'source' / 'upstream' / 'mudlib'
NPC = (MUD / 'd/swaylan/npc/hong_xiu.c').read_text(encoding='utf-8')


def define(name):
    return int(re.search(rf'#define {name}\s+(\d+)', NPC).group(1))


def test_room_and_table():
    room = (MUD / 'd/swaylan/gambling_house.c').read_text(encoding='utf-8')
    assert 'set("short", "如意賭坊");' in room and '查封' not in room.split('@LONG')[1]
    assert 'set("no_fight", 1);' in room and 'set("no_steal", 1);' in room
    table = (MUD / 'd/swaylan/obj/gamble_table.c').read_text(encoding='utf-8')
    assert 'set("no_get"' in table and 'bets_string()' in table


def test_limits():
    assert (define('MIN_BET'), define('MAX_BET'), define('MAX_GATES')) == (1, 100, 3)
    assert 'set("no_slave", 1);' in NPC


def test_house_always_has_the_edge():
    totals = {int(a): int(b) for a, b in re.findall(r'(\d+):(\d+)', re.search(r'ODDS_TOTAL\s+(.*)', NPC).group(1))}
    assert sorted(totals) == list(range(4, 18))
    rolls = list(product(range(1, 7), repeat=3))
    for n, odds in totals.items():
        assert sum(sum(r) == n for r in rolls) * (odds + 1) < 216, n
    assert define('ODDS_TRIPLE') == 180 and define('ODDS_TRIPLE') + 1 < 216
    assert define('ODDS_SAME') == 30 and 6 * (define('ODDS_SAME') + 1) < 216


def test_dealer_speaks_privately():
    assert 'command("say' not in NPC and 'message_vision' not in NPC


def test_bets_use_bank_deposit():
    # 使用者指示（2026-12-22）：賭注從錢莊存款扣，贏的錢存回存款，不動身上的錢
    assert 'who->add("bank_account", -amount * GOLD_VALUE)' in NPC
    assert 'who->add("bank_account", back * GOLD_VALUE)' in NPC
    assert 'pay_money' not in NPC and '/obj/money' not in NPC


def test_everyone_sees_winners_only():
    # 使用者指示（2026-12-23）：開盅後全場看得到贏的人，輸的人不公開
    assert 'if( result[who][0] > 0 ) show_winner(who, result[who][0]);' in NPC and 'tell_room(room, msg, ({ who }))' in NPC


def test_reminders_are_public():
    # 使用者指示（2026-12-23）：下注提醒與下好離手全場看得到
    for msg in ('有客官下注了', '就要開盅了', '下好離手！'):
        assert 'announce("' + msg in NPC, msg


def test_help():
    h = (MUD / 'docs/help/gamble2.txt').read_text(encoding='utf-8')
    for cmd in ('for big', 'for small', 'for same', 'for 555', 'for 5 ', 'for 05'):
        assert 'bet 10 ' + cmd in h, cmd
    width = lambda l: sum(2 if ord(c) > 0x2000 else 1 for c in l)
    assert max(map(width, h.splitlines())) <= 76
