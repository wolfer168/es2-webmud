# 提示字元「> 」之後冒出來的訊息先換行，避免黏在「> 」同一行（使用者指示，2026-12-09）。
# 起因：zMUD 觸發從行首比對丹爐藥香，黏在「> 」後面的那一行對不到，少算一次熟成。
from pathlib import Path

MSG = Path(__file__).resolve().parents[1] / 'source/upstream/mudlib/feature/char/message.c'


def test_prompt_sets_pending_and_messages_break_line():
    s = MSG.read_text(encoding='utf-8')
    prompt = s[s.index('write_prompt()'):]
    assert 'receive("> ");\n    prompt_pending = 1;' in prompt
    send = s[s.index('send_message(string msg)'):]
    send = send[:send.index('\n}\n')]
    # 自己下指令時的回應不補換行；已經以換行開頭的訊息也不補。
    assert '!(this_player() == this_object() && query_verb())' in send
    assert '!starts_with_newline(msg)' in send
    assert 'receive("\\n");' in send
    # 一般訊息都經過 send_message。
    assert 'send_message( msg );' in s
