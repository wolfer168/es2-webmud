#!/usr/bin/env python3
"""太乙觀 → 青邪宮 舊站路線圖：由 log 整理成資料，產生 docs/maps/ 下的 JSON、Markdown（格子圖）與 HTML（彩色圖）。

資料全部來自使用者提供的舊站走路 log（2026-12-05）；只收「走過的路」與「出口清單」，沒走過的出口以虛線格表示。
執行：python3 tools/build_taiyi_qingxie_route.py
"""
import json
from html import escape
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / 'docs' / 'maps'
BASE = '太乙觀至青邪宮路線'

# ───────────── 方向 ─────────────
VEC = {'north': (0, -1), 'south': (0, 1), 'east': (1, 0), 'west': (-1, 0),
       'northeast': (1, -1), 'northwest': (-1, -1), 'southeast': (1, 1), 'southwest': (-1, 1),
       'eastup': (1, -1), 'eastdown': (1, 1), 'westup': (-1, -1), 'westdown': (-1, 1),
       'northup': (0, -1), 'southdown': (0, 1),
       'southup': (-1, 1), 'northdown': (1, -1)}      # 這一對沒有天然的畫法，暫定（待使用者確認）
OPP = {'north': 'south', 'south': 'north', 'east': 'west', 'west': 'east', 'northeast': 'southwest',
       'southwest': 'northeast', 'northwest': 'southeast', 'southeast': 'northwest',
       'eastup': 'westdown', 'westdown': 'eastup', 'eastdown': 'westup', 'westup': 'eastdown',
       'northup': 'southdown', 'southdown': 'northup', 'southup': 'northdown', 'northdown': 'southup',
       'up': 'down', 'down': 'up'}
ABBR = {'north': 'n', 'south': 's', 'east': 'e', 'west': 'w', 'northeast': 'ne', 'northwest': 'nw',
        'southeast': 'se', 'southwest': 'sw', 'up': 'u', 'down': 'd'}


def kind_of(d):
    if d in ('up', 'down'):
        return 'layer'
    if d.endswith(('up', 'down')):
        return 'slope'
    return 'plain'


# ───────────── 房間資料（log 原文；已去掉「太陽正高掛在…」這類時間句） ─────────────
# (id, 短名, 區域, 圖層, 出口(照 log 順序), 敘述, NPC/物件, 備註)
A_TY, A_MT, A_CV, A_UP, A_QX, A_KX = '太乙觀', '青邪山路', '山洞', '上山小路', '青邪宮', '哭笑門'
R = []


def room(i, name, area, layer, exits, long, npcs=(), note='', tail=None):
    R.append(dict(id=i, name=name, area=area, layer=layer, exits=exits.split(), long=long.strip('\n'),
                  npcs=list(npcs), note=note, tail=tail or []))


room(1, '太乙觀觀門', A_TY, 0, 'southeast north', """
抬頭一望，上面有一塊木匾，上面寫著「太乙觀」三個大字，筆走
龍蛇，蒼勁有力，是太乙觀開山祖師留下的真跡。觀門是用桃木作成，
上面貼著兩道符咒，觀門前有兩隻石獅子，一左一右蹲在道觀的兩旁，
虎虎生風，令人望而卻步。""", ['小道童(Young taoist) x2', '石獅子(Stone lion) x2'])
room(2, '太乙觀前庭', A_TY, 0, 'west east south north', """
這裡是太乙觀的前庭，向前直走可以通往太乙觀觀內，東邊通過拱
門通往小空地去，西邊通往太乙觀的觀景亭去，前庭中栽種著許多的花
草，前面有一個階梯，可以進到觀內。""", ['太乙金身(Golden body)'])
room(3, '觀景亭', A_TY, 0, 'east north', """
這裡是太乙觀裡面取景角度最好的地方，放眼望去，可以看到山下
的景致，亭內有一個小石桌，旁邊有石椅，四根亭柱是用花崗石雕刻而
成的，亭柱上分別雕刻著龍、鳳、龜和麒麟四大祥獸的圖騰。通常進香
客或是閒遊的道士都會到這裡挑望大地、體會一下那種獨上高樓、望盡
天涯路的感受。""")
room(4, '通道', A_TY, 0, 'south north', """
這一條通道通往道士們的房間，通道的兩旁有一些盆栽跟花草，通
道的西邊有廂房，專門供給行腳道士或是進香客過宿用。""", note='敘述提到西邊有廂房，但出口沒有 west')
room(5, '通道', A_TY, 0, 'south north', """
通道是由石塊所構成，石塊與石塊中的縫隙中有一些小草長出來，
兩側的盆栽跟花木長的很茂盛，看來受到很好的照顧。西邊是廂房，往
北看去有一間大房間。""", note='敘述提到西邊有廂房，但出口沒有 west')
room(6, '通道', A_TY, 0, 'west south northeast', """
這裡是通道的盡頭，在你眼前有一間屋子，裡面是太乙觀道士們休
息睡覺的地方，西邊是供旅客過夜的廂房。兩邊的花草、樹木長的非常
的茂盛。在花叢中間有些許的空隙，可能是有小道童跑到裡面去玩。""")
room(7, '羊腸小徑', A_MT, 0, 'northwest southwest', """
走在羊腸小徑上，清風微送，參天古木的枝蔭提供了陰涼的樹影，小
徑的石階很乾淨，山壁上長滿了許多的小草，往小徑的旁邊望去，可以看
到有一些道士正在下面練習的。""")
room(8, '羊腸小徑', A_MT, 0, 'southeast north', """
在小徑的下面，你可以看到一間大房間，是太乙觀道童們和道士們居
住的地方，在你的四周都是參天古木，沿路下去可以通到太乙觀後山。""", ['進香客(Man)'])
room(9, '小路', A_MT, 0, 'south north', """
你現在站在小路上，向西邊望去，視野很寬闊，可以看到山腳下的景
色，在東面的山壁上長了許多雜草跟植物，地面上依然有著一行足跡通往
後山去。""")
room(10, '叉路口', A_MT, 0, 'south northeast', """
你現在來到了叉路口，向東北向東各有一條小徑。但是東邊的小徑似
乎已經不通了，而向東北的小徑則通向後山。""", note='東邊小徑「已經不通」，出口沒有 east')
room(11, '後山', A_MT, 0, 'southwest north', """
在你的周圍都是高聳的樹木，茂密的枝蔭讓陽光都照不進來，向東望
去，在地面上有一些已經被砍倒的樹木橫放在那，向西邊，向北邊都各有
一條路延伸過去。""", note='敘述提到向西也有路，但出口只有 southwest、north')
room(12, '後山小路', A_MT, 0, 'south north', """
來到這裡，你發現越來越偏僻了，耳邊偶爾會傳來一些野獸的叫聲，
聽起來令人毛骨悚然，向北邊望去，隱約可以看到一個山洞，往南可以回
到太乙觀去。""")
room(13, '山洞內', A_CV, 0, 'northwest south north', """
你彎身走進這個窄窄的小山洞中, 往前一看, 前頭黑漆漆的, 什麼
都看不清楚。一陣風從洞口吹了進來, 帶著洞中濃烈的青霉味, 襲上你
因冷而微微顫抖的軀體。""")
room(14, '山洞內', A_CV, 0, 'south north', """
這是一個陰溼幽暗的狹窄山洞內部, 往北邊看去是一片詭異的黑暗...。""")
room(15, '山洞出口', A_CV, 0, 'south northeast', """
這已經是山洞的盡頭。你的東北方是山洞的出口, 耀眼的陽光從那
裡映射進山洞較深處的的內壁... 你聽到許多吵雜的人群喧鬧聲從洞口
傳了進來, 似乎有大批人馬聚集在山洞的外頭。出了山洞沿著往上的路
徑便可到達「青邪宮」, 你心想, 這些人也是來青邪宮麼......難道,
今日便是青邪宮三十年的禁地約?""", ['哭笑門二代弟子「一劍秋落」駱聲秋(Lo sen chao)'],
     note='敘述帶「三十年禁地約」的活動語氣（與下一間廣場相同）')
room(16, '山洞前廣場', A_UP, 0, 'northup east southwest', """
這是一塊很寬闊的大廣場, 廣場的四周散布著一些零零散散的小石
塊。你見到許多的門派聚集在這, 來往的人群如車水馬龍般絡繹不絕,
大隊的人馬沿著上山的小路快步走著, 各門各派各幫各寨的掌門、龍頭
、幫主、嘍囉、弟子的臉上都露出興奮的表情, 好像對於這場青邪宮三
十年的禁地約, 有著某種很深切的期待! """, ['賈秋雨(Gia chiu-wu)', '太湖雙惡 徐小惡(Shu shao ea)'],
     note='log 在敘述後另有一行「東邊有一條較小的黃土路。」（疑為附加行）', tail=['東邊有一條較小的黃土路。'])
room(17, '上山小路', A_UP, 0, 'northup southdown east', """
你現在在一條小路上，向北走可以通往青邪宮去，路上也有許多的
人向著山上走去，向南就可以通到大廣場，可以看到有很多的人聚集在
那裡，顯得非常熱鬧。兩旁有許多的大樹聳立，茂密的枝蔭使人走在小
路上絲毫沒有炙熱得感覺。你的東邊有個小攤子。""", ['引水竹(Water bamboo)'])
room(18, '上山小路', A_UP, 0, 'southdown southup', """
你現在在通往青邪宮的路上，兩旁有許多茂密的枝蔭，地上有許多
的落葉，在你的身邊有許多的武林人士正在往青邪宮去參加盛會，看他
們步履輕盈，眼光內斂的樣子，應都是一些高手。""",
     ['武官(Lieutenant) x2', '振武軍營校尉 任常恩(Jen commando)'], note='出口 southup 通往下一間（見「待討論」第 2 點）')
room(19, '上山小路', A_UP, 0, 'westup west northdown', """
這裡是通往青邪宮的路上，再你的兩邊有許多的林蔭擋著炙熱的
陽光，讓你在這路上都覺得非常的清爽。向上望去你可以看到有一個
拱門，在微風中亦夾雜了許多的人聲，傳入你的耳中，看來青邪宮裡
應該是非常的熱鬧。你的西邊有一塊小小的空地。""")
def gate_art():
    """青邪宮牌樓：由 log 殘缺的排版依左右對稱與欄寬一致還原（▇、框線、◎ 都算 2 格寬，總寬 80）。"""
    def tower(top, mid):
        a = '┌' + '─' * 7 + '┐' if top == 'top' else '└' + '─' * 7 + '┘'
        return a
    rows = [' ' * 23 + '◢' + '█' * 15 + '◣',
            ' ' * 27 + '███' + ' ' * 14 + '███',
            '  ' + '┌─┐  ' * 9 + '┌─┐',
            '─┘□└' * 10]
    cen = ['╭' + '═' * 10 + '╮', '║    ╲        ╱    ║', '║     │  青  │     ║', '║   ◎│  邪  │◎   ║',
           '║     │  宮  │     ║', '║     │      │     ║']
    tw = ['┌' + '─' * 7 + '┐', '│' + ' ' * 14 + '│', '│   威鎮九域   │', '│    惡殘天    │', '│' + ' ' * 14 + '│',
          '└' + '─' * 7 + '┘']
    tw2 = [None, tw[1], '│   氣撼四方   │', '│    螻蟻地    │', tw[4], tw[5]]
    tw2[0] = tw[0]
    for k in range(6):
        if k % 2 == 0 or k == 5:
            l, r = '▇ ▇', '▇▇ '
            l2, r2 = ' ▇▇', '▇ ▇'
        else:
            l, r = ' ▇▇', '▇ ▇'
            l2, r2 = '▇ ▇', '▇▇ '
        rows.append(l + tw[k] + r + cen[k] + l2 + (tw2[k]) + r2)
    return rows


room(20, '青邪宮', A_QX, 0, 'eastdown eastup', '', note='牌樓圖形：log 貼上後排版走樣，已依左右對稱與欄寬還原（見「待討論」）；最底下是否還有一行，log 看不出來',
     tail=gate_art())
room(21, '青邪宮', A_QX, 0, 'westdown north', """
你站在青邪宮前的青石磚上, 望著青邪首門 [ 哭笑門 ] 巨大的雕
龍石柱, 富麗堂皇的青月石門。陣陣雄渾的戰鼓聲從廣場四周傳來, 一
聲一聲如悶雷般打進你激動不已的心房。四大門弟子各執七十斤大旗,
分立青石廣場四角, 或列陣, 或吶喊, 音厚隊整, 聲勢頗為驚人!""",
     ['青邪宮紅衣衛(Red guard) x2', '青邪宮武士(Thin guard) x4'])
room(22, '哭笑門前院', A_KX, 0, 'south north', """
前院的人潮似乎少了一點。你見到各派弟子在這或坐或躺, 或彼此
交談, 互推武藝。你的前方是個青石小拱門, 後面向外連至廣場, 往斜
上方可以看到聳立雲霄的青邪山一角隱沒在淡雅的霧氣裡, 煞是虛渺壯
觀。""")
room(23, '青石拱門', A_KX, 0, 'south north', """
一個青綠色的紋雕石拱, 拱門兩端各有一根四方石柱, 右柱刻著一
個俏皮的笑臉, 左柱刻著一個頹喪的哭臉。拱門上頭有著青邪宮主--殘
蟻師太親手烙上的 [哭笑不得] 四個大字, 拱門後的一副垂簾上面題著:""",
     ['青邪宮 黑衣衛(Black guard) x4'],
     tail=['', '               萬頃雲濤出海灘', '               天風浩蕩白鷗閒',
           '               舟人那識傷心地', '               遙指前程是秦關。', ''])
room(24, '門內通道', A_KX, 0, 'northwest south northeast', """
一條由硬紅杉鋪成的大走道。四周的燈火明亮異常, 令你睜不開眼。""")
room(25, '青邪宮哭笑門通道', A_KX, 0, 'west north southwest', """
左方看起來像是一個屯貨用的石室, 通道四周燈火通明, 使整個哭
笑門像一個絕美的不夜大城。""")
room(26, '青邪宮哭笑門通道', A_KX, 0, 'west northwest south', """
你的左方是哭笑門門主的內書房, 壁上的燈火映在內書房門角, 反
射出淡旦的鵝黃顏色, 投影在另一邊的紅杉木牆上, 顯得十分迷人。你
聽見人群的喧鬧聲從北邊傳來。""")
room(27, '內書房', A_KX, 0, 'east', """
這裡是哭笑門門主劉乙忘玄的內書房。一張桃木桌, 一把鑲金虎頭
椅, 地上鋪著色彩斑斕的五堂鎮陳家地毯, 壁上掛著幾幅前天朝名匠宋
娠娠的字帖和國畫...。 往上看, 可以由壁頂透明的斜窗望見外邊的天
色。""", note='指令 roll 筆筒（銅筆筒）：聽到北邊傳來「轟通! 轟通!」，疑似開啟北邊的機關（尚未找到變化處）')
room(28, '青邪宮哭笑門通道', A_KX, 0, 'southeast south north southwest', """
這是青邪宮四門中最令人嘆為觀止的巨大通道!往北直去,是哭笑門
門主的守衛鎮心,南邊是間擺滿各家名畫的龐大畫廊...。""")
room(29, '青邪宮哭笑門通道', A_KX, 0, 'south north', """
你走在一條金光耀眼寶氣四色的龐大通道裡,據說青邪宮四門中,以
劉乙忘玄的哭笑門最是巨大奢靡..你的兩旁是連著全道的壁畫, 上面畫
的是條威風凜凜的青色巨龍。""")
room(30, '青邪宮哭笑門通道', A_KX, 0, 'east south north', """
這是哭笑門中一條主要的通道, 通道的兩壁全是令人驚嘆的巨大壁
畫! 你隱約聽到北方的大廳傳來陣陣笑聲和哭聲...。""")
room(31, '哭笑門賓客房', A_KX, 0, 'west east up', """
這是哭笑門用來接待賓客的華麗客房,你走進這只見客房的四周美
麗奢侈到令你瞠目結舌!你聽著那群身著薄衫的妙齡婢女輕吟著令你心
醉的江南小調,你簡直有點樂不思蜀了......客房的左側有個樓梯通往
二樓及三樓的寢室...""", note='log 這間的敘述每行開頭多一個空格（排版殘留），已去除')
room(32, '哭笑門側道', A_KX, 0, 'west east south north', """
這是一條哭笑門的僕人和婢女經常穿梭其間的小通道, 你得小心地
閃過來來往往, 手中捧著大魚大肉的下人們, 否則被雕花烏骨雞潑了一
身可不是好受的..""", ['鄉婦(Woman) x2'])
room(33, '哭笑門側道', A_KX, 0, 'east south north', """
這是條人聲鼎沸, 滿是油膩和薰煙的送菜道路, 你見到許多上了年
紀的粗野老婦正站在廚房門口嘰嘰喳喳地說些鄉俗小事。你的東邊是個
廚房, 裡面傳來陣陣的菜香! 北邊是個倉庫,裡頭黑漆漆的。""", ['鄉婦(Woman)'])
room(34, '黑暗的貨倉', A_KX, 0, 'down south', """
你走進一間黑漆漆的倉庫, 靠著南邊傳來的微弱燈火, 才能稍稍地
看見地面那些高高堆起的貨物。你隱約看見貨倉的中央有個暗澄澄的梯
子通往下方的房間。""")
room(35, '雜物倉', A_KX, -1, 'up north', """
這是間充滿霉味的小房間, 除了滿地無用的雜物外 ...突然你仔細一瞧
竟發現北邊隱約露出一個小小暗暗的通道!""", ['小老鼠(Tiny mouse) x3'])
room(36, '哭笑門傳武廳', A_KX, -1, 'east south north', """
這裡是哭笑門最具有神密色彩的傳武內室, 廳中除了一些擺設兵器
的架子外, 最顯目的就是掛在大廳中央那幅大大的" 武 "字, 這裡的空
氣瀰漫著一股奇怪的霉味, 似乎很久沒人來過了, 你見到這座空堂的角
落有個奇怪的銅人像, 身上密密麻麻地好像畫了些什麼..大堂的另一角
是一張透著寒氣的圓型石床，東邊似乎有個空曠的庭院。""", ['陳韋(Chen wei)'])
room(37, '傳武廳旁的庭院', A_KX, -1, 'west east north', """
一個很普通的小庭院, 幾棵小小的盆栽放置在庭院的一角, 偶爾一陣微
風吹來, 令你神清氣爽。北邊是庭院的盡頭。""", ['採藥童(Herb child)'])
room(38, '庭院盡頭', A_KX, -1, 'south', """
這裡是庭院的盡頭, 庭院東側是一個頹圮的石亭, 石亭四周因久年
罕無人跡故顯得塵泥不堪, 你見到這裡四壁築滿了近二十尺高的土牆,
土牆壁因古舊而有點剝落, 在庭院另一個不起眼的角落有著一個古井。""",
     note='指令 jump 古井：跳下古井到枯井底（單向，回程走枯井底的 up）')
room(39, '枯井底', A_KX, -2, 'up', """
這是這口枯井的底部, 你發現這裡除了四壁的青苔和深稠的爛泥外
實在沒什麼值得你注意的。往上就能回去庭院中。""", ['「傻姑」阿畋(Fool girl)'])
room(40, '足少陰腎室-橫骨房', A_KX, -1, 'northwest south northeast', """
這裡便是哭笑門最為陰森恐怖的八穴鬼徑, 一個八角形的大廳, 八
條看不到盡頭的漆黑小徑, 暗藍色的霧氣布滿了每條小徑的盡頭....。
足少陰腎室之橫骨房, 八穴鬼徑第一大關, 傳說中武林最為忌諱的可怕
禁地, 在這裡, 每一秒空氣中都充滿了肅殺的窒息氣氛! 橫骨房中央的
地板上映著一幅詭異的圖畫。""", ['褰邵衣(Chen saou yi)'])
RM = {r['id']: r for r in R}

# ───────────── 走過的路（log 裡實際移動的順序；a 往 d 方向到 b） ─────────────
WALK = [(1, 'north', 2), (2, 'west', 3), (3, 'north', 4), (4, 'north', 5), (5, 'north', 6), (6, 'northeast', 7),
        (7, 'northwest', 8), (8, 'north', 9), (9, 'north', 10), (10, 'northeast', 11), (11, 'north', 12),
        (12, 'north', 13), (13, 'north', 14), (14, 'north', 15), (15, 'northeast', 16), (16, 'northup', 17),
        (17, 'northup', 18), (18, 'southup', 19), (19, 'westup', 20), (20, 'eastup', 21), (21, 'north', 22),
        (22, 'north', 23), (23, 'north', 24), (24, 'northeast', 25), (25, 'north', 26), (26, 'west', 27),
        (26, 'northwest', 28), (28, 'north', 29), (29, 'north', 30), (30, 'east', 31), (31, 'east', 32),
        (32, 'north', 33), (33, 'north', 34), (34, 'down', 35), (35, 'north', 36), (36, 'east', 37),
        (37, 'north', 38), (36, 'north', 40)]
SPECIAL = [(38, 'jump 古井', 39), (39, 'up', 38)]     # 指令出入／單向


# ───────────── 檢查與座標 ─────────────
def check():
    """走過的每一步，雙方的出口清單都要對得上。"""
    for a, d, b in WALK:
        assert d in RM[a]['exits'], (a, d)
        assert OPP[d] in RM[b]['exits'], (b, OPP[d])
    assert 'up' in RM[39]['exits']


def covered(i, d):
    for a, dd, b in WALK:
        if (a == i and dd == d) or (b == i and OPP[dd] == d):
            return True
    return any(a == i and dd == d for a, dd, b in SPECIAL)


def layout():
    pos, layers = {}, {}
    starts = {1: (0, 0), 35: (0, 0), 39: (0, 0)}
    for s, p in starts.items():
        pos[s] = p
    changed = True
    while changed:
        changed = False
        for a, d, b in WALK:
            if kind_of(d) == 'layer':
                continue
            for x, y, dd in ((a, b, d), (b, a, OPP[d])):
                if x in pos and y not in pos:
                    v = VEC[dd]
                    pos[y] = (pos[x][0] + v[0], pos[x][1] + v[1])
                    changed = True
    for i in RM:
        layers[i] = RM[i]['layer']
    seen = {}
    for i, p in pos.items():
        k = (layers[i], p)
        assert k not in seen, ('座標重疊', i, seen[k])
        seen[k] = i
    return pos


HINT = {(1, 'southeast'): '', (2, 'east'): '小空地（前庭敘述）', (2, 'north'): '觀內（前庭敘述：階梯進到觀內）',
        (6, 'west'): '廂房（敘述）', (16, 'east'): '較小的黃土路（敘述）', (17, 'east'): '小攤子（敘述）',
        (19, 'west'): '小小的空地（敘述）', (25, 'west'): '屯貨用的石室（敘述）', (28, 'south'): '龐大畫廊（敘述）',
        (31, 'up'): '二樓及三樓的寢室（敘述）', (33, 'east'): '大廚房（舊資料有此房，唯一出口 west，應即這格）', (37, 'east'): '', (40, 'northwest'): '八穴鬼徑',
        (40, 'northeast'): '八穴鬼徑'}


def unexplored(pos):
    """沒走過的出口 → 虛線格（同圖層內避開已佔用的格子）。"""
    occ = {(RM[i]['layer'], p): i for i, p in pos.items()}
    out, U = [], 0
    for r in R:
        for d in r['exits']:
            if covered(r['id'], d):
                continue
            hint = HINT.get((r['id'], d), '')
            if kind_of(d) == 'layer':
                out.append(dict(u=None, src=r['id'], dir=d, pos=None, hint=hint, nudged=False, layer=r['layer']))
                continue
            U += 1
            v = VEC[d]
            tgt = (pos[r['id']][0] + v[0], pos[r['id']][1] + v[1])
            p, nudged = tgt, False
            if (r['layer'], p) in occ:
                nudged = True
                cands = sorted(((dx, dy) for dx in range(-2, 3) for dy in range(-2, 3)),
                               key=lambda o: (abs(o[0]) + abs(o[1]), abs(o[0]) * 2 + abs(o[1])))
                for dx, dy in cands:
                    q = (tgt[0] + dx, tgt[1] + dy)
                    if (r['layer'], q) not in occ:
                        p = q
                        break
            occ[(r['layer'], p)] = 'u%d' % U
            out.append(dict(u=U, src=r['id'], dir=d, pos=p, hint=hint, nudged=nudged, layer=r['layer']))
    return out


# ───────────── 遊戲內 look 排版（照 adm/simul_efun/utf8.c 的 cjk_wrap） ─────────────
NO_LINE_START = '﹗！？﹖，﹐。﹒、；﹔：﹕」』）】〉》…'


def wrap(s, width=70, first=4):
    lines, out, n, prev = [], ' ' * first, first, 0
    for ch in s:
        w = 2 if len(ch.encode()) > 1 else 1
        if ch == '\n':
            if prev > 1:
                continue
            ch = ' '
        prev = w
        if (w > 1 or ch == ' ') and n + w > width and ch not in NO_LINE_START:
            lines.append(out)
            out, n = '', 0
        if ch == ' ' and n == 0:
            continue
        out += ch
        n += w
    lines.append(out)
    return lines


def exit_line(ex):
    if len(ex) == 1:
        return '    這裡唯一的出口是 %s。' % ex[0]
    return '    這裡明顯的出口是 %s 和 %s。' % ('、'.join(ex[:-1]), ex[-1])


def look_lines(r):
    """房間在遊戲裡 look 的樣子（不含玩家、不含時間天氣句）。"""
    lines = ['%s - ' % r['name']]
    if r['long']:
        lines += wrap('\n'.join(l.strip() for l in r['long'].split('\n')))
    lines += r['tail']
    if r['id'] != 20:
        lines.append(exit_line(r['exits']))
    else:
        lines.append(exit_line(r['exits']))
    lines += ['  ' + n for n in r['npcs']]
    return lines


def overhang(r):
    """敘述若有標點凸出行尾（超過 70 寬）就回報。"""
    bad = []
    if not r['long']:
        return bad
    for l in wrap('\n'.join(x.strip() for x in r['long'].split('\n'))):
        w = sum(2 if len(c.encode()) > 1 else 1 for c in l)
        if w > 70:
            bad.append((w, l))
    return bad


# ───────────── 輸出：JSON ─────────────
def build_json(pos, un):
    return dict(
        note='太乙觀→青邪宮 舊站路線（來源：使用者提供 log，2026-12-05）。座標 x 向右、y 向下（北在上），每層獨立。',
        rooms=[dict(id=r['id'], name=r['name'], area=r['area'], layer=r['layer'], x=pos[r['id']][0], y=pos[r['id']][1],
                    exits=r['exits'], long=r['long'].replace('\n', ''), tail=r['tail'], npcs=r['npcs'], note=r['note'])
               for r in R],
        walked=[dict(a=a, dir=d, b=b, reverse=OPP[d]) for a, d, b in WALK],
        special=[dict(a=a, cmd=d, b=b) for a, d, b in SPECIAL],
        unexplored=[dict(u=u['u'], from_room=u['src'], dir=u['dir'], x=None if u['pos'] is None else u['pos'][0],
                         y=None if u['pos'] is None else u['pos'][1], layer=u['layer'], hint=u['hint'],
                         nudged=u['nudged']) for u in un])


# ───────────── 輸出：Markdown（格子圖＋清單） ─────────────
def ascii_map(pos, un, layer):
    items = {}
    for i, p in pos.items():
        if RM[i]['layer'] == layer:
            items[p] = '[%02d]' % i
    for u in un:
        if u['pos'] is not None and u['layer'] == layer:
            items[u['pos']] = '(u%02d)' % u['u']
    xs = [p[0] for p in items]
    ys = [p[1] for p in items]
    x0, y0 = min(xs), min(ys)
    PW, PH = 12, 4
    W = (max(xs) - x0 + 1) * PW + 2
    H = (max(ys) - y0) * PH + 1
    cv = [[' '] * W for _ in range(H)]

    def put(c, r, s):
        for k, ch in enumerate(s):
            if 0 <= r < H and 0 <= c + k < W:
                cv[r][c + k] = ch

    def ctr(p):
        return (p[0] - x0) * PW + 5, (p[1] - y0) * PH

    def line(a, b, style):
        (c1, r1), (c2, r2) = ctr(a), ctr(b)
        dx, dy = (b[0] > a[0]) - (b[0] < a[0]), (b[1] > a[1]) - (b[1] < a[1])
        ch = {'plain': ('-', '|', '/', '\\'), 'slope': ('=', '!', '*', '*'), 'unex': ('.', ':', '.', '.'),
              'special': ('~', '~', '~', '~')}[style]
        if dy == 0:
            for c in range(min(c1, c2) + 3, max(c1, c2) - 2):
                put(c, r1, ch[0])
        elif dx == 0:
            for r in range(min(r1, r2) + 1, max(r1, r2)):
                put(c1, r, ch[1])
        else:
            for k in range(1, PH):
                c = c1 + dx * (PW * k // PH)
                put(c, r1 + dy * k, ch[2] if dx * dy < 0 else ch[3])
            # 斜線：東北/西南用 /，東南/西北用 \
            if style in ('plain', 'unex'):
                for k in range(1, PH):
                    c = c1 + dx * (PW * k // PH)
                    put(c, r1 + dy * k, '/' if dx * dy < 0 else '\\') if style == 'plain' else None

    for a, d, b in WALK:
        if kind_of(d) == 'layer' or RM[a]['layer'] != layer or RM[b]['layer'] != layer:
            continue
        line(pos[a], pos[b], 'slope' if kind_of(d) == 'slope' else 'plain')
    for u in un:
        if u['pos'] is not None and u['layer'] == layer:
            line(pos[u['src']], u['pos'], 'unex')
    for p, lab in items.items():
        c, r = ctr(p)
        put(c - len(lab) // 2, r, lab)
    # 北在上：y 最小的在最上面，已是畫布由上而下
    return '\n'.join(''.join(row).rstrip() for row in cv)


def build_md(pos, un):
    L = []
    A = L.append
    A('# 太乙觀 → 青邪宮 舊站路線（草稿，待使用者確認）')
    A('')
    A('狀態：**草稿（2026-12-05）**，尚未製作成遊戲房間。來源：使用者提供的舊站走路 log。')
    A('彩色版請開 `%s.html`；機器可讀的資料在 `%s.json`；產生程式 `tools/build_taiyi_qingxie_route.py`。' % (BASE, BASE))
    A('')
    A('## 圖例')
    A('')
    A('| 符號 | 意思 |')
    A('|---|---|')
    A('| `[05]` | 走過的房間（編號見下表） |')
    A('| `(u03)` | **沒走過**的出口，目的地未知（網頁版是虛線方格） |')
    A('| `-` `|` `/` `\\` | 一般方向（走過） |')
    A('| `=` `!` `*` | 帶 up／down 的方向（eastup、westdown…），網頁版為橘色。東北上＝往右上、西北上＝往左上、東南下（eastdown）＝往右下 |')
    A('| `~` | 指令出入（jump 古井） |')
    A('| `.` `:` | 沒走過的出口 |')
    A('')
    A('一格 ＝ 一個房間；北在上。**不同樓層分開畫**（up／down 不佔平面格）。')
    names = {0: '地面層（太乙觀 → 青邪宮 → 哭笑門通道）', -1: '地下一層（雜物倉 → 傳武廳 → 八穴鬼徑入口）', -2: '地下二層（枯井底）'}
    for ly in (0, -1, -2):
        A('')
        A('## 格子圖：%s' % names[ly])
        A('')
        A('```')
        A(ascii_map(pos, un, ly))
        A('```')
    A('')
    A('層間連接：`[34]` 黑暗的貨倉 ─down→ `[35]` 雜物倉（`[35]` up 回 `[34]`）；`[38]` 庭院盡頭 ─**jump 古井**→ `[39]` 枯井底（`[39]` up 回 `[38]`）；'
      '`[31]` 賓客房 的 up 通往二、三樓寢室（沒走過）。')
    A('')
    A('## 房間清單（40 間）')
    A('')
    A('| 編號 | 房名 | 區域 | 圖層 | 格子 (x,y) | 出口（log 原樣） | NPC／物件 | 備註 |')
    A('|---:|---|---|---|---|---|---|---|')
    ln = {0: '地面', -1: '地下一層', -2: '枯井底'}
    for r in R:
        A('| %d | %s | %s | %s | %d,%d | %s | %s | %s |' % (
            r['id'], r['name'], r['area'], ln[r['layer']], pos[r['id']][0], pos[r['id']][1], ' '.join(r['exits']),
            '、'.join(r['npcs']), r['note']))
    A('')
    A('「格子」是這份草稿的相對座標：x 向右、y 向下（北在上），每層各自以該層起點為 0,0。')
    A('')
    A('## 走過的路（依 log 順序）')
    A('')
    A('| 從 | 方向 | 到 | 回程 | 種類 |')
    A('|---|---|---|---|---|')
    kn = {'plain': '一般', 'slope': '斜上／斜下', 'layer': '上下樓層'}
    for a, d, b in WALK:
        A('| %d %s | %s | %d %s | %s | %s |' % (a, RM[a]['name'], d, b, RM[b]['name'], OPP[d], kn[kind_of(d)]))
    for a, d, b in SPECIAL:
        A('| %d %s | %s | %d %s | %s | 指令／單向 |' % (a, RM[a]['name'], d, b, RM[b]['name'],
                                                    '（無）' if d.startswith('jump') else 'down 不是出口（單向）'))
    A('')
    A('每一步的雙方出口清單都已對過（走去的方向與回來的方向都在各自的「這裡明顯的出口」裡）。')
    A('')
    A('## 沒走過的出口（虛線格）')
    A('')
    A('| 虛線格 | 從房間 | 方向 | 敘述線索 | 備註 |')
    A('|---|---|---|---|---|')
    for u in un:
        lab = ('(u%02d)' % u['u']) if u['u'] else '（樓層出口）'
        A('| %s | %d %s | %s | %s | %s |' % (lab, u['src'], RM[u['src']]['name'], u['dir'], u['hint'] or '—',
                                              '格子被占用，已挪位' if u['nudged'] else ''))
    A('')
    A('另外，敘述有提到、但出口清單沒有的方向：4、5、6 號通道的「西邊廂房」、10 號叉路口的「東邊小徑（已不通）」、'
      '11 號後山的「向西一條路」。這些依出口清單為準，**沒有畫成虛線格**。')
    A('')
    A('## 遊戲內呈現（look 的樣子）')
    A('')
    A('照 `cjk_wrap()` 排版（每行 70 寬、第一行空四格、標點不放行首）；已去掉「太陽正高掛在西方…」這類時間句；NPC 只列非玩家的。')
    A('敘述內容是 log 原文，**尚未**改成新版的全形標點與撰寫規範（待確認後再處理）。')
    for r in R:
        A('')
        A('### %d. %s' % (r['id'], r['name']))
        A('')
        A('```')
        A('\n'.join(look_lines(r)))
        A('```')
        if overhang(r):
            A('')
            A('> 注意：這間有標點凸出行尾。')
        if r['note']:
            A('')
            A('> 備註：' + r['note'])
    return '\n'.join(L) + '\n'


# ───────────── 輸出：HTML ─────────────
AREA_COLOR = {A_TY: '#cfe6ff', A_MT: '#d6f0cf', A_CV: '#e6dccd', A_UP: '#fff1bf', A_QX: '#ffd5d5', A_KX: '#c9efe9'}
AREA_EDGE = {A_TY: '#4c8dd6', A_MT: '#5aa64a', A_CV: '#8a6d4b', A_UP: '#c9a227', A_QX: '#d65a5a', A_KX: '#2f9e8f'}
EC = {'plain': '#343a40', 'slope': '#e8590c', 'layer': '#1c7ed6', 'special': '#c2255c', 'unex': '#868e96'}
CW, CH, BW, BH, PAD = 176, 104, 144, 62, 60


def svg_layer(pos, un, layer, title):
    cells = [(i, pos[i]) for i in RM if RM[i]['layer'] == layer]
    us = [u for u in un if u['pos'] is not None and u['layer'] == layer]
    xs = [p[0] for _, p in cells] + [u['pos'][0] for u in us]
    ys = [p[1] for _, p in cells] + [u['pos'][1] for u in us]
    x0, y0 = min(xs), min(ys)
    Wd = (max(xs) - x0) * CW + BW + PAD * 2
    Ht = (max(ys) - y0) * CH + BH + PAD * 2

    def c(p):
        return (p[0] - x0) * CW + PAD + BW / 2, (p[1] - y0) * CH + PAD + BH / 2

    s = ['<svg xmlns="http://www.w3.org/2000/svg" width="%d" height="%d" viewBox="0 0 %d %d" class="map">' % (Wd, Ht, Wd, Ht)]
    # 線
    labels = []
    for a, d, b in WALK:
        if kind_of(d) == 'layer' or RM[a]['layer'] != layer or RM[b]['layer'] != layer:
            continue
        k = kind_of(d)
        (x1, y1), (x2, y2) = c(pos[a]), c(pos[b])
        w = 3.5 if k == 'slope' else 3
        s.append('<line x1="%.1f" y1="%.1f" x2="%.1f" y2="%.1f" stroke="%s" stroke-width="%s" stroke-linecap="round"/>' % (x1, y1, x2, y2, EC[k], w))
        if k == 'slope':
            off = 62 if x1 == x2 else 0
            tmp = ' ⚠暫定畫法' if d in ('southup', 'northdown') else ''
            labels.append(((x1 + x2) / 2 + off, (y1 + y2) / 2, '%s ⇄ %s%s' % (d, OPP[d], tmp), EC[k]))
    for u in us:
        (x1, y1), (x2, y2) = c(pos[u['src']]), c(u['pos'])
        s.append('<line x1="%.1f" y1="%.1f" x2="%.1f" y2="%.1f" stroke="%s" stroke-width="2.5" stroke-dasharray="7 6"/>' % (x1, y1, x2, y2, EC['unex']))
        if kind_of(u['dir']) == 'slope':
            labels.append(((x1 + x2) / 2, (y1 + y2) / 2, u['dir'], EC['slope']))
    for a, d, b in SPECIAL:
        if RM[a]['layer'] == layer and RM[b]['layer'] != layer:
            pass
    # 方塊
    for i, p in cells:
        r = RM[i]
        x, y = c(p)
        x, y = x - BW / 2, y - BH / 2
        s.append('<g class="room" data-id="%d" tabindex="0"><title>%s</title>' % (i, escape('%d %s（%s）' % (i, r['name'], r['area']))))
        s.append('<rect x="%.1f" y="%.1f" width="%d" height="%d" rx="8" fill="%s" stroke="%s" stroke-width="2.5"/>' % (x, y, BW, BH, AREA_COLOR[r['area']], AREA_EDGE[r['area']]))
        s.append('<text x="%.1f" y="%.1f" class="rid">%d</text>' % (x + 8, y + 16, i))
        chips = []
        for a, d, b in WALK:
            if kind_of(d) == 'layer':
                if a == i:
                    chips.append(('%s ⇢ %d' % ('▼' if d == 'down' else '▲', b), EC['layer'], False))
                if b == i:
                    chips.append(('%s ⇠ %d' % ('▲' if d == 'down' else '▼', a), EC['layer'], False))
        for a, d, b in SPECIAL:
            if a == i and d.startswith('jump'):
                chips.append(('▼ jump 古井 ⇢ %d' % b, EC['special'], False))
            if a == i and d == 'up':
                chips.append(('▲ up ⇢ %d' % b, EC['layer'], False))
        for u in un:
            if u['u'] is None and u['src'] == i:
                chips.append(('%s %s ？' % ('▲' if u['dir'] == 'up' else '▼', u['dir']), EC['unex'], True))
        s.append('<text x="%.1f" y="%.1f" class="rname" text-anchor="middle">%s</text>' % (x + BW / 2, y + (31 if chips else 38), escape(r['name'])))
        for k, (t, col, dash) in enumerate(chips):
            cw = 9 * len(t) * 0.62 + 14
            cx, cy = x + BW - cw - 4, y + BH - 22 - k * 18
            s.append('<rect x="%.1f" y="%.1f" width="%.1f" height="16" rx="8" fill="#fff" stroke="%s" stroke-width="1.5"%s/>' % (cx, cy, cw, col, ' stroke-dasharray="3 3"' if dash else ''))
            s.append('<text x="%.1f" y="%.1f" class="chip" fill="%s" text-anchor="middle">%s</text>' % (cx + cw / 2, cy + 12, col, escape(t)))
        s.append('</g>')
    for u in us:
        x, y = c(u['pos'])
        x, y = x - BW / 2, y - BH / 2
        s.append('<g class="unex"><title>%s</title>' % escape('未走過：%d %s 的 %s 方向%s' % (u['src'], RM[u['src']]['name'], u['dir'], '（' + u['hint'] + '）' if u['hint'] else '')))
        s.append('<rect x="%.1f" y="%.1f" width="%d" height="%d" rx="8" fill="#fff" stroke="%s" stroke-width="2.2" stroke-dasharray="7 5"/>' % (x, y, BW, BH, EC['unex']))
        s.append('<text x="%.1f" y="%.1f" class="rid" fill="#868e96">u%02d</text>' % (x + 8, y + 16, u['u']))
        s.append('<text x="%.1f" y="%.1f" class="uname" text-anchor="middle">？ %s</text>' % (x + BW / 2, y + BH / 2 + 2, escape(u['dir'])))
        if u['hint']:
            s.append('<text x="%.1f" y="%.1f" class="uhint" text-anchor="middle">%s</text>' % (x + BW / 2, y + BH / 2 + 20, escape(u['hint'].split('（')[0])))
        if u['nudged']:
            s.append('<text x="%.1f" y="%.1f" class="uhint" fill="#e03131" text-anchor="end">⚠ 位置已挪</text>' % (x + BW - 8, y + 16))
        s.append('</g>')
    for lx, ly, t, col in labels:
        tw = (len(t) - t.count('暫定畫法') * 3) * 6.4 + t.count('暫定畫法') * 36 + 12
        s.append('<rect x="%.1f" y="%.1f" width="%.1f" height="18" rx="9" fill="#fff" stroke="%s" stroke-width="1.5"/>' % (lx - tw / 2, ly - 9, tw, col))
        s.append('<text x="%.1f" y="%.1f" class="elabel" fill="%s" text-anchor="middle">%s</text>' % (lx, ly + 4, col, escape(t)))
    s.append('</svg>')
    return '<h2>%s</h2><div class="scroll">%s</div>' % (escape(title), ''.join(s))


def colored_look(r):
    out = []
    for k, l in enumerate(look_lines(r)):
        e = escape(l)
        if k == 0:
            e = '<b class="t">%s</b>' % e
        elif l.startswith('    這裡'):
            e = e.replace('明顯的出口是', '明顯的出口是').replace('唯一的出口是', '唯一的出口是')
            head, _, tail = e.partition(' ')
            for d in sorted(OPP, key=len, reverse=True):
                pass
            import re
            e = re.sub(r'\b([a-z]+)\b', lambda m: '<span class="ex %s">%s</span>' % (kind_of(m.group(1)) if m.group(1) in OPP else '', m.group(1)), e)
        elif l.startswith('  ') and not l.startswith('    '):
            e = '<span class="npc">%s</span>' % e
        out.append(e)
    return '\n'.join(out)


def build_html(pos, un):
    data = {r['id']: dict(look='\n'.join(look_lines(r)), name=r['name'], area=r['area'], note=r['note'],
                          exits=r['exits'], pos=pos[r['id']]) for r in R}
    qs = [
        ('【擱置】現有 d/taiyi 與舊 log 的太乙觀不同', '使用者 2026-12-05 決定先擱置，之後會再修改；目前 1～6 號只當參考。'),
        ('【已決定，已標記】northup／southup 的畫法', '暫定畫法可接受；圖上 southup／northdown 的線標有「⚠暫定畫法」。'),
        ('【已還原】20 號青邪宮牌樓', '依左右對稱與欄寬還原，請看 20 號的 look 呈現是否像原樣；最底下是否還有一行（例如門檻），log 看不出來。'),
        ('【已接受】27 號與 28 號格子衝突', '舊站不是嚴格方格，虛線格已挪位並標記，製作時以出口為準。'),
        ('活動語氣的敘述（尚未決定，製作敘述時再問）', '15 山洞出口、16 山洞前廣場的舊敘述寫著「今日便是青邪宮三十年的禁地約」，各門派人馬聚集。'
         '意思是：這段文字是「正在辦大會」的情景；新版遊戲裡要不要一直維持這個盛況，還是改寫成平常的樣子。另外 16 號敘述後面多出一行「東邊有一條較小的黃土路。」，'
         '其實就是在說東邊那個出口（u06），可以併進敘述。現在先全部照舊稿，不用回答。'),
        ('【無妨】房名重複', '圖上以編號區分，製作時另訂檔名。'),
        ('【已知】27 號 roll 筆筒', '使用者知道變化處在哪，不需補走。'),
        ('沒走過的出口怎麼補', '我連不上舊站，不能自己走。能做的有兩種：①從專案裡的舊資料找到對應房間（已找到 33 東邊＝大廚房；八穴鬼徑另有氣穴房、中注房、盲俞室，但接在 40 號的哪個方向要走過才知道）；'
         '②需要您或其他玩家再走一次並貼 log，我再補進圖。需要補的：31 up（寢室）、28 south／southwest、25 west（石室）、40 的 northwest／northeast、前面 u01～u04 等。'),
        ('【照原名】NPC', '之後製作時照原本名字；ID 拼音（陳、賈、駱、褰）屆時再確認。'),
    ]
    h = []
    h.append('<!DOCTYPE html><html lang="zh-Hant"><head><meta charset="utf-8"><title>太乙觀 → 青邪宮 路線圖（草稿）</title>')
    h.append('''<style>
body{font-family:"Noto Sans TC","Microsoft JhengHei",sans-serif;margin:0;background:#f4f5f7;color:#212529}
header{padding:14px 24px;background:#fff;border-bottom:1px solid #dee2e6}
h1{margin:0 0 4px;font-size:22px} h2{margin:26px 0 8px;font-size:18px}
.wrap{display:flex;gap:18px;align-items:flex-start;padding:0 24px 40px}
.left{flex:1;min-width:0} .right{width:560px;position:sticky;top:8px;max-height:96vh;overflow:auto}
.scroll{overflow:auto;background:#fff;border:1px solid #dee2e6;border-radius:8px;padding:4px}
.legend{display:flex;flex-wrap:wrap;gap:8px 22px;margin:10px 0 0;font-size:13px}
.legend span{display:inline-flex;align-items:center;gap:6px}
.sw{display:inline-block;width:28px;height:0;border-top:4px solid}
.bx{display:inline-block;width:16px;height:12px;border:2px solid;border-radius:3px}
.map .rid{font-size:11px;fill:#495057;font-weight:700} .map .rname{font-size:15px;font-weight:700;fill:#212529}
.map .chip{font-size:10px;font-weight:700} .map .elabel{font-size:11px;font-weight:700}
.map .uname{font-size:14px;fill:#868e96;font-weight:700} .map .uhint{font-size:11px;fill:#868e96}
.room{cursor:pointer} .room:hover rect,.room.sel rect{stroke-width:5;filter:drop-shadow(0 0 4px rgba(0,0,0,.35))}
pre.look{background:#101418;color:#d9dee3;padding:12px 14px;border-radius:8px;font:14px/1.45 "Noto Sans Mono CJK TC","MS Gothic",monospace;white-space:pre;overflow:auto;margin:0}
pre.look .t{color:#4dd0e1} pre.look .npc{color:#ffd54f}
.ex{color:#8ce99a} .ex.slope{color:#ffa94d;font-weight:700} .ex.layer{color:#74c0fc;font-weight:700}
.card{background:#fff;border:1px solid #dee2e6;border-radius:8px;padding:12px 14px;margin-bottom:12px}
.note{color:#c92a2a;font-size:13px;margin-top:6px}
table{border-collapse:collapse;font-size:13px;background:#fff} td,th{border:1px solid #dee2e6;padding:4px 8px;text-align:left}
th{background:#f1f3f5} ol.q li{margin:8px 0;line-height:1.55} details{margin:6px 0}
summary{cursor:pointer;font-weight:700}
</style></head><body>''')
    h.append('<header><h1>太乙觀 → 青邪宮 路線圖（舊站 log 整理，草稿）</h1>')
    h.append('<div>40 間走過的房間；虛線格是沒走過的出口。<b>點任何房間</b>，右邊顯示它在遊戲裡 look 的樣子。北在上。</div>')
    h.append('<div class="legend">')
    for a, col in AREA_COLOR.items():
        h.append('<span><i class="bx" style="background:%s;border-color:%s"></i>%s</span>' % (col, AREA_EDGE[a], a))
    h.append('<span><i class="bx" style="border-style:dashed;border-color:#868e96"></i>沒走過（虛線格）</span>')
    h.append('<span><i class="sw" style="border-color:%s"></i>一般方向</span>' % EC['plain'])
    h.append('<span><i class="sw" style="border-color:%s"></i>斜上／斜下（eastup、westdown…）</span>' % EC['slope'])
    h.append('<span><i class="sw" style="border-color:%s"></i>上下樓層（▲▼）</span>' % EC['layer'])
    h.append('<span><i class="sw" style="border-color:%s"></i>指令出入（jump 古井）</span>' % EC['special'])
    h.append('<span><i class="sw" style="border-top-style:dashed;border-color:%s"></i>沒走過的出口</span>' % EC['unex'])
    h.append('</div></header><div class="wrap"><div class="left">')
    h.append(svg_layer(pos, un, 0, '地面層：太乙觀 → 青邪宮 → 哭笑門通道（1～34）'))
    h.append(svg_layer(pos, un, -1, '地下一層：雜物倉 → 傳武廳 → 庭院／八穴鬼徑入口（35～38、40）；由 34 號貨倉 down 下來'))
    h.append(svg_layer(pos, un, -2, '地下二層：枯井底（39）；由 38 號庭院盡頭 jump 古井 跳下'))
    h.append('<h2>待討論</h2><div class="card"><ol class="q">')
    for t, d in qs:
        h.append('<li><b>%s</b><br>%s</li>' % (escape(t), escape(d).replace('`', '')))
    h.append('</ol></div>')
    h.append('<h2>沒走過的出口</h2><table><tr><th>虛線格</th><th>從房間</th><th>方向</th><th>線索</th></tr>')
    for u in un:
        h.append('<tr><td>%s</td><td>%d %s</td><td>%s</td><td>%s</td></tr>' % (('u%02d' % u['u']) if u['u'] else '樓層出口', u['src'], escape(RM[u['src']]['name']), u['dir'], escape(u['hint'])))
    h.append('</table>')
    h.append('<h2>走過的路</h2><table><tr><th>從</th><th>方向</th><th>到</th><th>回程</th></tr>')
    for a, d, b in WALK:
        k = kind_of(d)
        col = EC[k]
        h.append('<tr><td>%d %s</td><td style="color:%s;font-weight:700">%s</td><td>%d %s</td><td>%s</td></tr>' % (a, escape(RM[a]['name']), col, d, b, escape(RM[b]['name']), OPP[d]))
    for a, d, b in SPECIAL:
        h.append('<tr><td>%d %s</td><td style="color:%s;font-weight:700">%s</td><td>%d %s</td><td>%s</td></tr>' % (a, escape(RM[a]['name']), EC['special'], escape(d), b, escape(RM[b]['name']), '（單向）' if d.startswith('jump') else '—'))
    h.append('</table></div><div class="right"><div class="card"><b id="ttl">點選左邊的房間</b><div id="meta"></div></div><pre class="look" id="look">（遊戲內 look 的樣子會顯示在這裡）</pre></div></div>')
    h.append('<div style="padding:0 24px 40px"><h2>全部房間：遊戲內 look 呈現</h2>')
    for r in R:
        h.append('<details id="r%d"><summary>%d. %s（%s）</summary><pre class="look">%s</pre>%s</details>' % (
            r['id'], r['id'], escape(r['name']), r['area'], colored_look(r), ('<div class="note">備註：%s</div>' % escape(r['note'])) if r['note'] else ''))
    h.append('</div>')
    h.append('<script>const D=%s;' % json.dumps({str(k): dict(look=v['look'], name=v['name'], area=v['area'], note=v['note'], exits=v['exits']) for k, v in data.items()}, ensure_ascii=False))
    h.append('''
document.querySelectorAll('.room').forEach(g=>{const f=()=>{document.querySelectorAll('.room.sel').forEach(x=>x.classList.remove('sel'));g.classList.add('sel');
const d=D[g.dataset.id];document.getElementById('ttl').textContent=g.dataset.id+'. '+d.name+'（'+d.area+'）';
document.getElementById('meta').innerHTML='出口：'+d.exits.join('、')+(d.note?'<div class="note">備註：'+d.note+'</div>':'');
document.getElementById('look').textContent=d.look;};g.addEventListener('click',f);g.addEventListener('keydown',e=>{if(e.key==='Enter')f()});});
</script></body></html>''')
    return '\n'.join(h)


def main():
    check()
    pos = layout()
    un = unexplored(pos)
    OUT.mkdir(parents=True, exist_ok=True)
    (OUT / (BASE + '.json')).write_text(json.dumps(build_json(pos, un), ensure_ascii=False, indent=1), encoding='utf-8')
    (OUT / (BASE + '.md')).write_text(build_md(pos, un), encoding='utf-8')
    (OUT / (BASE + '.html')).write_text(build_html(pos, un), encoding='utf-8')
    print('房間', len(R), '走過', len(WALK), '虛線格', sum(1 for u in un if u['pos']), '凸出', [r['id'] for r in R if overhang(r)])


if __name__ == '__main__':
    main()
