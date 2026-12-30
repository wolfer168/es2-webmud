"""巫師指令 warlog：戰事紀錄（使用者指示，2026-12-30）。"""
from pathlib import Path

MUD = Path(__file__).resolve().parents[1] / 'source/upstream/mudlib'


def test_warlog_command_and_daemon():
    cmd = (MUD / 'cmds/wiz/warlog.c').read_text(encoding='utf-8')
    d = (MUD / 'daemon/misc/war_log_d.c').read_text(encoding='utf-8')
    assert 'query_records()' in cmd and 'int help(object me)' in cmd
    assert '#define MAX_RECORDS 20' in d
    assert 'DATA_DIR + "daemon/war_log"' in d


def test_events_write_war_log():
    py = (MUD / 'daemon/misc/pingyang_war_d.c').read_text(encoding='utf-8')
    lee = (MUD / 'daemon/misc/lee_raid_d.c').read_text(encoding='utf-8')
    for src, ev in ((py, '"pingyang"'), (lee, '"lee"')):
        assert f'WAR_LOG_D->war_start({ev}' in src
        assert 'WAR_LOG_D->war_end(log_no' in src
