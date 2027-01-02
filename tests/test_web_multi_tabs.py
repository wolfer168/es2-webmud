"""一頁多開的角色分頁（web/multi.html、multi_host.js、pane_tabs.js）。"""
from pathlib import Path

R = Path(__file__).resolve().parents[1]
WEB = R / 'web'


def test_index_redirects_desktop_to_multi_host():
    html = (WEB / 'index.html').read_text(encoding='utf-8')
    assert "location.replace('/multi.html'" in html
    # 分頁本身、手機、單頁與預覽模式不轉。
    assert '(pane|single|preview)' in html
    assert '(hover: none) and (pointer: coarse)' in html


def test_room_title_replaced_by_pane_tabs():
    html = (WEB / 'index.html').read_text(encoding='utf-8')
    assert 'id="paneTabs"' in html
    assert 'consoleRoomTitle' not in html
    assert 'consoleRoomTitle' not in (WEB / 'app.js').read_text(encoding='utf-8')


def test_multi_host_loads_panes():
    host = (WEB / 'multi_host.js').read_text(encoding='utf-8')
    assert '/index.html?pane=' in host
    assert 'beforeunload' in host
    assert '/multi_host.js' in (WEB / 'multi.html').read_text(encoding='utf-8')


def test_pane_reports_login_and_output():
    app = (WEB / 'app.js').read_text(encoding='utf-8')
    assert 'paneTabs?.setName(pendingLoginId)' in app
    assert 'paneTabs?.noteOutput()' in app
    # 指令紀錄在分頁之間同步。
    assert "window.addEventListener('storage'" in app


def test_colon_prefix_sends_to_all_panes():
    app = (WEB / 'app.js').read_text(encoding='utf-8')
    assert "/^[:：]/.test(raw)" in app
    assert 'paneTabs?.broadcast(all)' in app
    assert 'broadcast(line)' in (WEB / 'multi_host.js').read_text(encoding='utf-8')


def test_login_screen_switches_back_to_logged_out_profile():
    app = (WEB / 'app.js').read_text(encoding='utf-8')
    assert "automation.profile&&/使用者代號" in app
    assert "automation.useProfile('')" in app
