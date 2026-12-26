#!/usr/bin/env python3
"""把遊戲在主機上寫過的存檔（例如中文字典 data/chinese.o、表情 data/emoted.o）
和 git 上的新版本做三方合併，讓主機更新不會被這些檔案擋住，也不會丟掉任何一邊的內容。

用法：
  python3 merge_lpc_save.py BASE LOCAL NEW OUT [--chinese-commands]

  BASE   上次更新時 git 裡的版本（不存在就給一個不存在的路徑，當成空的）
  LOCAL  主機上遊戲寫過的版本
  NEW    這次 git 拉下來的新版本
  OUT    合併結果寫到這裡（可以和 NEW 同一個檔）

合併規則（以每個詞條為單位，例如字典裡的一個英文字）：
  - 主機上新增或改過的詞條（和 BASE 不同）保留主機的版本；
  - git 新增或改過、主機沒動的詞條用 git 的版本；
  - 兩邊都改了同一個詞條而且改得不一樣時，用 git 的版本，並印出來提醒；
  - 主機上刪掉、git 沒動的詞條就刪掉。

--chinese-commands：另外印出遊戲裡要下的 chinese 指令，
  讓正在執行的遊戲（記憶體裡還是舊字典）補上這次新增或改過的詞。
  不這樣做的話，下次有人在遊戲裡下 chinese 時，記憶體裡的舊字典會蓋掉檔案。

只動檔案內容的「詞條」，字串裡的跳脫字元原樣保留，不會改變編碼。
"""
import os
import sys


def skip_value(s, i):
    """從 s[i] 開始略過一個 LPC 存檔的值，傳回值結束後的位置。"""
    if s.startswith('"', i):
        i += 1
        while True:
            c = s[i]
            if c == '\\':
                i += 2
            elif c == '"':
                return i + 1
            else:
                i += 1
    if s.startswith('({', i) or s.startswith('([', i):
        depth = 0
        while i < len(s):
            if s.startswith('"', i):
                i = skip_value(s, i)
                continue
            if s.startswith('({', i) or s.startswith('([', i):
                depth += 1
                i += 2
                continue
            if s.startswith('})', i) or s.startswith('])', i):
                depth -= 1
                i += 2
                if depth == 0:
                    return i
                continue
            i += 1
        raise ValueError('括號沒有對上')
    # 數字等純量
    while i < len(s) and s[i] not in ',:])}\n':
        i += 1
    return i


def parse_mapping(raw):
    """把 ([k:v,...]) 拆成 [(k, v), ...]，k、v 都是原始文字。"""
    if not raw.startswith('(['):
        return None
    items = []
    i = 2
    while not raw.startswith('])', i):
        k_end = skip_value(raw, i)
        key = raw[i:k_end]
        if raw[k_end] != ':':
            raise ValueError('詞條格式不對：%r' % raw[i:k_end + 20])
        v_end = skip_value(raw, k_end + 1)
        items.append((key, raw[k_end + 1:v_end]))
        i = v_end
        if raw[i] == ',':
            i += 1
    if raw[i + 2:].strip():
        raise ValueError('結尾多出東西')
    return items


def read_save(path):
    """傳回 (第一行, [(變數名, 原始值)])。檔案不存在就當成空的。"""
    if not path or not os.path.exists(path):
        return None, []
    with open(path, 'rb') as f:
        text = f.read().decode('utf-8', 'surrogateescape')
    header = None
    vars_ = []
    for line in text.split('\n'):
        if not line:
            continue
        if line.startswith('#') and header is None and not vars_:
            header = line
            continue
        name, _, value = line.partition(' ')
        vars_.append((name, value))
    return header, vars_


def merge3(base, local, new, label, conflicts):
    """三方合併一組 (key, value) 清單，保留 new 的順序，主機新加的接在後面。"""
    b, l, n = dict(base), dict(local), dict(new)
    out = {}
    order = [k for k, _ in new] + [k for k, _ in local if k not in n]
    for k in order:
        in_b, in_l, in_n = k in b, k in l, k in n
        local_changed = (in_l != in_b) or (in_l and l[k] != b[k])
        new_changed = (in_n != in_b) or (in_n and n[k] != b[k])
        if local_changed and new_changed and (in_l != in_n or (in_l and l[k] != n[k])):
            conflicts.append('%s %s' % (label, k))
            if in_n:
                out[k] = n[k]
        elif local_changed:
            if in_l:
                out[k] = l[k]
        elif in_n:
            out[k] = n[k]
    return [(k, out[k]) for k in order if k in out]


def unquote(raw):
    """把存檔裡的字串還原成遊戲裡看到的文字（只用在印指令）。"""
    if not raw.startswith('"'):
        return raw
    s = raw[1:-1]
    out = []
    i = 0
    while i < len(s):
        if s[i] == '\\' and i + 1 < len(s):
            out.append(s[i + 1])
            i += 2
        else:
            out.append(s[i])
            i += 1
    return ''.join(out)


def main(argv):
    args = [a for a in argv if not a.startswith('--')]
    if len(args) != 4:
        print(__doc__)
        return 2
    base_p, local_p, new_p, out_p = args
    _, base = read_save(base_p)
    h_local, local = read_save(local_p)
    h_new, new = read_save(new_p)
    header = h_new or h_local

    conflicts = []
    names = [n for n, _ in new] + [n for n, _ in local if n not in dict(new)]
    bd, ld, nd = dict(base), dict(local), dict(new)
    merged = []
    commands = []
    for name in names:
        pb, pl, pn = (parse_mapping(d.get(name, '([])')) for d in (bd, ld, nd))
        if pb is not None and pl is not None and pn is not None:
            items = merge3(pb, pl, pn, name, conflicts)
            merged.append((name, '([' + ''.join('%s:%s,' % kv for kv in items) + '])'))
            if name == 'dict':
                old = dict(pl)
                for k, v in items:
                    if old.get(k) != v:
                        commands.append('chinese %s==%s' % (unquote(k), unquote(v)))
        else:
            items = merge3([(name, bd[name])] if name in bd else [],
                           [(name, ld[name])] if name in ld else [],
                           [(name, nd[name])] if name in nd else [], name, conflicts)
            merged.extend(items)

    text = ''
    if header:
        text += header + '\n'
    text += ''.join('%s %s\n' % kv for kv in merged)
    tmp = out_p + '.merge-tmp'
    with open(tmp, 'wb') as f:
        f.write(text.encode('utf-8', 'surrogateescape'))
    os.replace(tmp, out_p)

    for c in conflicts:
        print('  兩邊都改了，採用 git 的版本：%s' % c)
    if '--chinese-commands' in argv:
        for c in commands:
            print('CMD\t' + c)
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
