# 網頁版：背景狀態查詢（webhud）的回覆停在藏起來的提示字元「> 」上時，
# 下一則訊息開頭的換行不顯示，避免每則訊息之間多一行空白（使用者回報，2026-12-11）。
# 遊戲在提示字元後的第一則主動訊息前補換行（feature/char/message.c，給 zMUD 用），網頁要吃掉它。
from pathlib import Path

APP = Path(__file__).resolve().parents[1] / 'web/app.js'


def test_hud_poll_reports_trailing_prompt_and_arms_prompt_pending():
    s = APP.read_text(encoding='utf-8')
    assert 'function endsAtPrompt(text)' in s
    assert 'done:true,endsAtPrompt:endsAtPrompt(whole)' in s
    assert 'endsAtPrompt:endsAtPrompt(str)' in s
    body = s[s.index('function print(s,system=false)'):]
    body = body[:body.index('\n}\n')]
    assert 'hudAtPrompt=!!hud.endsAtPrompt' in body
    # 要在畫完這段之後才設，否則 compactGameOutput 會把它清掉。
    assert body.index('renderVisible(shown,system,stick);') < body.index('if(hudAtPrompt)promptPending=true;')
