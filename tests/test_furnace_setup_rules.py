# 丹爐：沒架設放不進東西（A-17）、爐裡有東西不能拆（A-18）。使用者指示，2026-12-06。
# 設計文件：docs/martial_arts/龍圖丹派_煉丹流程.md 第 3.4 節
from pathlib import Path

MUD = Path(__file__).resolve().parents[1] / 'source' / 'upstream' / 'mudlib'


def read(p):
    return (MUD / p).read_text(encoding='utf-8')


def test_message_defined_without_command_words():
    h = read('daemon/misc/heat_b.h')
    assert '#define NOT_SET_UP "這座丹爐還沒架穩，放不進東西。"' in h


def test_put_checks_setup_before_put_all():
    s = read('daemon/misc/heat_commands.c')
    check = 'if (dest->is_heat_furnace() && !dest->query_direction())'
    assert check in s
    # 要在 put all 逐件處理之前擋下，訊息才只出現一次。
    assert s.index(check) < s.index('if (item == "all") {')


def test_furnace_accept_object_and_dispose():
    s = read('obj/alchemist/heat_furnace.c')
    acc = s[s.index('int accept_object('):]
    acc = acc[:acc.index('}')]
    assert 'if (!direction) return notify_fail(NOT_SET_UP' in acc
    disp = s[s.index('int do_dispose('):]
    assert disp.index('if (sizeof(all_inventory(ob)))') < disp.index('ob->take_down();')
    assert '裡還有東西，得先取出來才能請下來。' in disp
    assert 'dispose' not in disp[disp.index('if (sizeof(all_inventory(ob)))'):disp.index('ob->take_down();')].split('notify_fail', 1)[1]


def test_direction_shown_bright_green():
    # A-12：房間裡的 <坎位> 整段亮綠色（使用者指示，2026-12-07）。
    s = read('obj/alchemist/heat_furnace.c')
    assert '#include <ansi.h>' in s
    assert 'str += " " + HIG + "<" + query_direction_name() + ">" + NOR;' in s
