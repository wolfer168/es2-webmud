"""訊息欄分割（往上翻看先前訊息時上下兩區）與計時器頁面（使用者指示，2026-12-06）。"""
from pathlib import Path
R = Path(__file__).parents[1]
html = (R / 'web/index.html').read_text(encoding='utf-8')
app = (R / 'web/app.js').read_text(encoding='utf-8')
auto = (R / 'web/automation.js').read_text(encoding='utf-8')
css = (R / 'web/styles.css').read_text(encoding='utf-8')


def test_split_view_present():
    assert 'id="termSplit"' in html and 'id="terminalLive"' in html
    assert 'function openTermSplit()' in app and 'function closeTermSplit()' in app
    # 是否分割跟著「是否貼底」：往上翻就分割，回到最新就合回。
    assert 'syncTermSplit();}' in app
    # 分割時上方不長新內容（才追得到底、合回），合回時補上這段期間的訊息。
    assert 'if(termSplitOn){pushSplitPending(html,endsLine);appendLiveHtml(html,endsLine);return;}' in app
    assert 'for(const [html,endsLine] of pending)appendTerminalHtml(html,endsLine);' in app
    # 只有玩家自己捲動才會離開最新訊息；瀏覽器微調捲動位置不會自動分割。
    assert 'else if(termPointerHeld||Date.now()-lastUserScrollAt<1500)stickToBottom=false;' in app
    assert "termLive?.addEventListener('wheel'" in app
    assert ':is(#terminal,#terminalLive)' in css and '.console-panel.term-split-on' in css


def test_timer_page_and_save_keeps_window():
    assert 'data-tmr-tab="options"' not in html and 'id="tmrLoopBtn"' in html and 'id="tmrFireAt"' in html
    assert "loop:tmrLoop" in auto
    # 確定只存檔、不關視窗；取消仍然關視窗。
    assert 'fillTriggerForm(saved);dialog.close()' not in auto and 'fillTimerForm(saved);dialog.close()' not in auto
    assert "fillTriggerForm(auto.state.triggers.find(x=>x.id===selectedTrigger)||null);dialog.close();" in auto
