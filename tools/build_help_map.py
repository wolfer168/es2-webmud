#!/usr/bin/env python3
"""產生 help map 的區域相對位置圖（比照網頁地圖的方格）。

畫布以「格」為單位：一格 = 兩個半形寬（中文字、框線字都佔一格；zMUD 與網頁版都這樣顯示）。
方塊寬 5 格、高 3 行；欄距 6 格、列距 5 行。四個字的區域名，方塊往空的一側加寬一格。
用法：python3 tools/build_help_map.py   → 重新產生 docs/help/map.txt
新增或改接區域時，改下面的 box()／連線，再重跑一次。
"""
PX, PY = 6, 5
COL0, ROW0 = -2, -4
W, H = 40, 80
cv = [['  '] * W for _ in range(H)]
B = {}


def cx(c): return (c - COL0) * PX
def ry(r): return (r - ROW0) * PY


def put(x, y, g):
    cv[y][x] = g


def box(key, c, r, name, span=1, grow=0):
    """grow: -1 往左加寬一格、1 往右加寬一格。"""
    left = cx(c) + (grow if grow < 0 else 0)
    right = cx(c) + 4 + (span - 1) * PX + (grow if grow > 0 else 0)
    top = ry(r)
    B[key] = dict(l=left, r=right, t=top, b=top + 2)
    put(left, top, '╭'); put(right, top, '╮')
    put(left, top + 2, '╰'); put(right, top + 2, '╯')
    for x in range(left + 1, right):
        put(x, top, '─'); put(x, top + 2, '─')
    put(left, top + 1, '│'); put(right, top + 1, '│')
    inner = (right - left - 1) * 2          # 半形寬
    pad = inner - len(name) * 2
    label = ' ' * (pad // 2) + name + ' ' * (pad - pad // 2)
    put(left + 1, top + 1, label)
    for x in range(left + 2, right):
        put(x, top + 1, '')


def center(k, c=None):
    if c is not None:
        return cx(c) + 2
    return (B[k]['l'] + B[k]['r']) // 2


def v(a, b, x=None):
    """a 在上、b 在下，直線（可拉長）。"""
    x = center(a) if x is None else x
    for y in range(B[a]['b'] + 1, B[b]['t']):
        put(x, y, '│')


def h(a, b):
    """a 在左、b 在右，橫線接在方塊中間那一行。"""
    y = B[a]['t'] + 1
    for x in range(B[a]['r'] + 1, B[b]['l']):
        put(x, y, '─')


def se(a, b):
    """a 在左上、b 在右下：從 b 的左上角往左上畫到 a 底下。"""
    x, y = B[b]['l'] - 1, B[b]['t'] - 1
    while y > B[a]['b']:
        put(x, y, '╲'); x -= 1; y -= 1


def ne(a, b):
    """a 在左下、b 在右上：從 a 的右上角往右上畫到 b 底下。"""
    x, y = B[a]['r'] + 1, B[a]['t'] - 1
    while y > B[b]['b']:
        put(x, y, '╱'); x += 1; y -= 1


def sw(a, b):
    """a 在右上、b 在左下：從 b 的右上角往右上畫到 a 底下。"""
    x, y = B[b]['r'] + 1, B[b]['t'] - 1
    while y > B[a]['b']:
        put(x, y, '╱'); x += 1; y -= 1


def text(x, y, s):
    put(x, y, s)
    n = sum(2 if ord(ch) > 127 else 1 for ch in s)
    for k in range(1, (n + 1) // 2):
        put(x + k, y, '')

# ---------- 羿水北岸 ----------
box('孟家莊', 1, -4, '孟家莊')
box('青邪宮', -1, -3, '青邪宮')
box('風城', 1, -3, '風城')
box('天山', 2, -3, '天山')
box('太乙觀', -2, -2, '太乙觀')
box('野羊山', 0, -2, '野羊山')
box('水月村', 1, -2, '水月村')
box('亂葬崗', -1, -1, '亂葬崗')
box('李家村', 2, -1, '李家村')
box('雪亭鎮', 0, 0, '雪亭鎮', span=2)
box('雪吟莊', 2, 0, '雪吟莊')
box('振武軍營', -1, 1, '振武軍營', grow=-1)
box('老松林', 1, 1, '老松林')
box('康平村', 2, 1, '康平村')
box('五堂鎮', -1, 2, '五堂鎮')
box('百花村', 2, 2, '百花村')
box('黑風山寨', 3, 2, '黑風山寨', grow=1)
box('喬陰東郊', 2, 3, '喬陰東郊', grow=1)
box('喬陰縣', 1, 4, '喬陰縣')

v('孟家莊', '風城')
h('風城', '天山')
v('風城', '水月村')
ne('太乙觀', '青邪宮')
se('太乙觀', '亂葬崗')
se('亂葬崗', '雪亭鎮')
v('野羊山', '雪亭鎮')
v('水月村', '雪亭鎮')
ne('雪亭鎮', '李家村')
h('雪亭鎮', '雪吟莊')
sw('雪亭鎮', '振武軍營')
se('雪亭鎮', '老松林')
h('老松林', '康平村')
se('老松林', '百花村')
v('振武軍營', '五堂鎮', x=center('五堂鎮'))
v('老松林', '喬陰縣')
se('五堂鎮', '喬陰縣')
ne('喬陰縣', '喬陰東郊')
ne('喬陰東郊', '黑風山寨')

# ---------- 羿水與渡船 ----------
RIV = ry(5) + 2
for x in range(0, 35):
    put(x, RIV, '～')
text(cx(-1) - 4, RIV, ' 羿  水 ')

# ---------- 羿水南岸 ----------
box('冷梅莊', 0, 6, '冷梅莊')
box('寶蓮寺', 2, 6, '寶蓮寺')
box('密林', 3, 6, '密林')
box('紫煙鎮', -1, 7, '紫煙鎮')
box('水嵐縣', 0, 7, '水嵐縣', span=3)
box('武威軍營', 1, 8, '武威軍營', grow=1)
box('步玄派', 3, 8, '步玄派')

v('冷梅莊', '水嵐縣', x=center('冷梅莊'))
v('寶蓮寺', '水嵐縣', x=center('寶蓮寺'))
h('紫煙鎮', '水嵐縣')
ne('水嵐縣', '密林')
se('水嵐縣', '步玄派')
v('水嵐縣', '武威軍營', x=center(None, 1))

# 渡船：五堂鎮 ～ 紫煙鎮（虛線）
fx = center('五堂鎮')
for y in range(B['五堂鎮']['b'] + 1, B['紫煙鎮']['t']):
    if y != RIV:
        put(fx, y, '：')
text(fx + 1, RIV - 1, '渡船')

MAP = [''.join(row).rstrip() for row in cv[:B['步玄派']['b'] + 1]]

HEAD = """【區域相對位置圖】

  這張圖只標出各區域大致的相對位置與往來方向，不代表實際距離；有些線拉長了，
  只是為了排得下。圖上的線照出口的方向畫，例如雪亭鎮往西北走就到亂葬崗。
  區域裡的路，還得靠你自己走一趟。
"""

TAIL = """
  ─ │ ╱ ╲  走路可以到的相鄰區域
  ：           搭船往來

◎ 交通
  五堂鎮河邊有渡船過羿水，往返紫煙鎮的渡口。
  五堂鎮口有人力車，往返青邪宮的青邪廣場。

◎ 區域裡的地方
  老松林：往深處走是迷霧森林。
  風城：將軍府內院的北邊是八寶樓。
  喬陰東郊：白雲觀在這一帶。
  黑風山寨：包括黑森林、黑風山、黑風寨。
  密林：水嵐縣東郊的密林深處，有賊人盤據。

相關：help movement、help world
"""

if __name__ == '__main__':
    import os, sys
    out = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))),
                       'source', 'upstream', 'mudlib', 'docs', 'help', 'map.txt')
    body = HEAD + '\n' + '\n'.join(MAP) + '\n' + TAIL
    if '--print' in sys.argv:
        print(body, end='')
    else:
        open(out, 'w', encoding='utf-8').write(body)
        print('寫入', out)
