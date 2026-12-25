from pathlib import Path

# 死亡變鬼魂、還陽、巫師升級都會重新 setup()，指令處理不可重複掛上，
# 否則失敗的指令會被重跑好幾次（例如 save 被擋下時「會從這裡開始」印三行）。
# 使用者同意，2026-12-25。
ROOT = Path(__file__).resolve().parents[1]
CMD = ROOT / 'source/upstream/mudlib/feature/char/command.c'


def test_init_command_adds_each_action_once():
    s = CMD.read_text(encoding='utf-8')
    assert 'private int has_own_action(string fun);' in s
    assert 'if( !has_own_action("command_hook") ) add_action("command_hook", "", 1);' in s
    assert 'if( !has_own_action("cmd_quit") ) add_action("cmd_quit", "quit");' in s
    assert 'wizardp(this_object()) && !has_own_action("cmd_update")' in s
    assert 'act[2] == this_object() && act[3] == fun' in s


if __name__ == '__main__':
    test_init_command_adds_each_action_once()
    print('ok')
