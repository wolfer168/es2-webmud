#!/usr/bin/env python3
"""青邪宮後花園（d/chin/garden）：產生十七間房間檔。

哭笑門鎮心（d/chin/n22）的石門往北就是這裡，也是青邪封鬼戰事開戰的地方（祭壇獻上虎心）。
設計文件：docs/AREA_CHIN_WAR.md（使用者定案，2027-01-02、2027-01-03）。
執行：python3 tools/build_chin_garden.py
房間檔是產生的；改敘述、出口、特殊指令請改這支再重跑。

- 哭笑門外小徑、破舊小屋、小屋內、紅衣女子四間照舊站原文全文引用（使用者提供的舊站紀錄）。
- 其餘十三間是新寫的：從銅人道起算 n、n、n、w、nw、n、n、w 走到祭壇，另有三格支線
  （題壁長廊、半塌涼亭、偏院）。寫的是武林中人和鬼王鬼將拚過的舊戰場，不寫道士作法、不放墳。
- 鬼物（戰事的鬼將、鬼兵）不進這裡（使用者指示，2027-01-02）。
"""
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
MUD = ROOT / 'source' / 'upstream' / 'mudlib'
OUT = MUD / 'd' / 'chin' / 'garden'
G = '/d/chin/garden/'
WAR_D = '/daemon/misc/chin_war_d'


def lpc(s):
    return s.replace('\\', '\\\\').replace('"', '\\"')


def guard():
    return ('    if( me->is_busy() || me->is_fighting() )\n'
            '        return notify_fail("你現在沒有辦法這麼做。\\n");\n')


# 房間：檔名 → dict(short, long, exits, objects, detail, outdoors, code, init, source)
R = {}

# ───────────── 舊站原文四間 ─────────────
R['path'] = dict(
    short='哭笑門外小徑', source='舊站原文',
    long='原來石門的北邊是條邪氣衝天荒涼枯澀的黃土小徑..你只見到這條景物蕭條的羊腸小徑遠遠通到看不到盡頭的北方..'
         '你仔細觀察小徑四周, 野草遍生、枯葉零落、屍臭刺鼻、野鴉亂啼..充滿了難以記數的不吉之象! '
         '路旁擺著一個貼著大乘十戒符的骯髒水缸, 水面上布滿了一堆又肥又大的水蛭, 由缸壁脫落的痕跡來算, 這個地區已被遺棄近十年了..。',
    exits={'east': 'hut', 'north': 'wild_path', 'south': '/d/chin/n22'},
    objects={'/d/chin/npc/ghost_crow': 4, '/d/chin/obj/ten_pot': 1},
    detail={'石門': '一面擎天的巨石門，從這一頭看不到門環，也找不到可以使力的地方。你忽然發現石門左下的一處類似機關的地方好像有一道刀痕。',
            '刀痕': '是口寶刀砍過後留下的痕跡，如果有同樣的刀，可以揮舞 (swing) 看看。'},
    outdoors=True,
    init=[('do_swing', 'swing'), ('do_south', 'south'), ('do_south', 'go')],
    code=r'''/* 石門（哭笑門鎮心 n22 北牆）：只能從外面開，劉乙忘玄看過血衣才揮袖開門（劉乙忘玄檔 accept_object）；
   從這一側要開，得用清風刀照著門上的刀痕揮一刀（舊站原文，使用者指示，2027-01-03）。
   開著的時候兩邊都能走；青邪封鬼戰事進行中，石門整場都開著（/daemon/misc/chin_war_d）。
   開關狀態記在這間房間，鎮心（n22）看這裡決定北邊的出口。 */
#define N22 "/d/chin/n22"

static int gate_open;

int query_gate_open() { return gate_open; }

private void gate_msg(string msg)
{
    object n22 = find_object(N22);

    tell_room(this_object(), msg);
    if( objectp(n22) ) tell_room(n22, msg);
}

// secs > 0：開 secs 秒後自己關上；0：一直開著，等 close_gate()。
void open_gate(int secs)
{
    remove_call_out("close_gate");
    gate_open = 1;
    if( secs > 0 ) call_out("close_gate", secs);
}

void close_gate()
{
    remove_call_out("close_gate");
    if( !gate_open ) return;
    if( WAR_D->query_running() ) return;     // 戰事中石門開著，收兵時才關
    gate_open = 0;
    gate_msg("石門發出一陣沉悶的聲響﹐緩緩地闔上了。\n");
}

int do_swing(string arg)
{
    object me = this_player(), blade;

    if( !arg ) return notify_fail("你要揮舞什麼？\n");
    blade = present(arg, me);
    if( !objectp(blade) || !blade->id(arg) ) return notify_fail("你身上沒有這樣東西。\n");
    if( base_name(blade) != "/d/chin/obj/wind_power_blade" )
        return notify_fail("你揮了幾下﹐" + blade->name() + "怎麼也砍不出門上那樣的痕跡。\n");
''' + guard() + r'''    if( gate_open ) return notify_fail("石門已經開著了。\n");
    tell_object(me, "你揮舞著手中的清風刀，試圖砍出同樣的痕跡 ...\n");
    message("vision", me->name() + "揮舞著手中的清風刀﹐對著石門上的刀痕比劃。\n", this_object(), ({ me }));
    tell_room(this_object(), HIC "就在" + me->name() + "手中清風刀划過門上的痕跡時，一道耀眼的青光迸發而出。\n" NOR);
    open_gate(GATE_SECS);
    gate_msg("石門發出沉悶的聲響﹐緩緩地打開了！\n");
    return 1;
}

// 石門關著：往南的出口看不見，也走不過去。
int do_south(string arg)
{
    string dir = query_verb() == "go" ? arg : query_verb();

    if( dir != "south" || gate_open || this_player()->query("chin_war_ghost") ) return 0;
    write("石門緊緊地闔著﹐你推了幾下﹐紋絲不動。\n");
    return 1;
}

varargs mixed query(string prop, int raw)
{
    mixed data = ::query(prop, raw);
    mapping shown;

    if( raw || gate_open ) return data;
    if( prop == "exits/south" ) return 0;
    if( prop == "exits" && mapp(data) ) {
        shown = ([]);
        foreach(string dir, mixed dest in data)
            if( dir != "south" ) shown[dir] = dest;
        return shown;
    }
    return data;
}
''')

R['hut'] = dict(
    short='破舊小屋', source='舊站原文',
    long='這是一間位在小徑東邊的破舊小屋, 小屋的門半掩著, 當有風吹過小屋的門就會發出淒涼的嘎嘎聲..'
         '小屋前的臺階上隱隱露出青光, 四周的雜草叢生, 令人目驚心的是小屋左壁上那一灘血紅的黑血..'
         '突然風一停, 你仔細傾聽, 小屋內似乎傳來陣陣哀怨淒清的女人歌聲!',
    exits={'west': 'path', 'enter': 'hut_inside'},
    detail={'臺階': '臺階的石縫裡隱隱透出一層青光，湊近了卻又看不出是從哪裡來的。',
            '黑血': '一灘早已乾透的黑血，從牆腳一路潑到屋簷下，看得出當年流血的人傷得極重。'},
    outdoors=True,
)

R['hut_inside'] = dict(
    short='小屋內', source='舊站原文',
    long='你摸黑走進小屋的內部, 突然一陣強烈的殺氣和屍臭襲捲了你的全身!!你不由自主地退了幾步, '
         '卻被地下一團軟綿綿的東西絆倒..你慌張地站起來, 發現自己的臉上濕濕黏黏的, 似乎是沾上了什麼..'
         '當你正慌亂不定時, 一股掌風像個火球似地落在你身前! 啪! 一聲, 將一盞油燈打燃了起來! '
         '你順著微弱的燈光看去, 只見地上躺滿了屍體, 每張臉上的眼珠都被人剖了下來! '
         '一張小桌斜斜地攤在你前方, 桌上的刀痕多的讓你心寒..你很奇怪地想著小徑和此地的年歲似乎充滿矛盾....'
         '再向前看去, 你見到一名紅衣女子倚在小屋東面的木柱旁, 她低著頭喃喃低語, 你聽不清楚她說些什麼, '
         '但由她一手揮掌燃燈的功夫看來, 她與青邪小徑的戰亂定有非同小可的關聯!!',
    exits={'leave': 'hut', 'near': 'lady_room'},
    objects={'/d/chin/npc/hurt_fighter': 5},
    detail={'屍體': '地上橫七豎八躺著好幾具屍體，衣著各不相同，每張臉上的眼珠都被剖了下來，看得你背脊發涼。',
            '油燈': '一盞粗陶油燈，燈芯短得只剩一截，火光忽明忽暗。',
            '小桌': '一張斜斜攤著的小桌，桌面上刀痕交錯，一道疊著一道，數也數不清。',
            '畫像': '上面畫的是一位舞刀的俊美少年，畫的一角有些翹開了，後面好像有甚麼東西，可以搜 (search) 看看。'},
    init=[('do_search', 'search')],
    code=r'''/* search 畫像：畫像後面藏著清風刀（舊站原文）。
   要先聽紅衣女子說過那件事（她看過血衣、大叫「他沒死」，記號 chin/red_lady_told，見 /d/chin/npc/red_lady.c）；
   一次重置只找得到一把。 */
static int blade_taken;

void reset()
{
    ::reset();
    blade_taken = 0;
}

int do_search(string arg)
{
    object me = this_player(), blade;

    if( arg != "畫像" ) return 0;
''' + guard() + r'''    if( !me->query_temp("chin/red_lady_told") || blade_taken ) {
        tell_object(me, "你在畫像四周摸索了一陣﹐除了一手的灰塵﹐什麼也沒找到。\n");
        return 1;
    }
    blade = new("/d/chin/obj/wind_power_blade");
    blade_taken = 1;
    if( blade->move(me) ) tell_object(me, "你在畫像後面發現了一柄寶刀﹐順手取了下來。\n");
    else if( blade->move(this_object()) ) tell_object(me, "你在畫像後面發現了一柄寶刀﹐可是你拿不動了﹐寶刀「噹」的一聲落在地上。\n");
    else { destruct(blade); blade_taken = 0; return 1; }
    message("vision", me->name() + "掀開牆上的畫像﹐從後面找出了一柄刀。\n", this_object(), ({ me }));
    return 1;
}
''')

R['lady_room'] = dict(
    short='紅衣女子', source='舊站原文',
    long='你大膽地向神秘的紅衣女子靠了過去, 並全身緊張地戒備著..你見到柱子上刻著一些模糊的字, '
         '你好奇的是紅衣女子身後那面牆上掛著的那幅畫像... 那張刀和劍痕遍布的小桌上是一把聖氣逼人銀光亂洩的短劍, '
         '你忍不住向它多瞧了幾眼! 紅衣女子輕輕哼著你從未聽過的奇異小調, 你仔細地傾聽關於她淒美的故事...。',
    exits={'back': 'hut_inside'},
    objects={'/d/chin/npc/red_lady': 1},
    detail={'畫像': '陰暗的小屋內的牆壁上有張畫像，不過這裡距離牆壁太遠，你看不太清楚。',
            '柱子': '柱子上刻著幾行模糊的字，依稀認得出一個「飛」字，其餘的都被刀痕劃花了。',
            '字': '柱子上刻著幾行模糊的字，依稀認得出一個「飛」字，其餘的都被刀痕劃花了。'},
)

# ───────────── 新寫的十三間（設計頁第五版，使用者 2027-01-03 確認） ─────────────
# (檔名, 房名, 敘述, 出口, 可看的東西)
NEW = [
    ('wild_path', '荒徑', '黃土小徑到這裡被兩旁的亂石擠得更窄，石縫裏卡著幾片發黑的碎布，看得出原本是衣襟的顏色。腳下的土一塊深一塊淺，深的地方踩下去有些發黏，一股陳年的腥氣跟著鑽了上來。',
     {'south': 'path', 'north': 'bronze_path'}, {}),
    ('bronze_path', '銅人道', '兩尊破舊的銅人一左一右立在路中，身上的漆早已剝盡，胸口各有一個被硬生生打穿的窟窿。銅人原本面朝北方，不知被什麼力道扭了半圈，如今直瞪著來路，像是當年守不住，回頭要把人攔下。',
     {'south': 'wild_path', 'north': 'garden_gate'},
     {'銅人': '一尊銅鑄的武人，胸口被打穿了一個拳頭大的窟窿，窟窿邊緣的銅片全往外翻，像是被什麼東西從裡面硬生生撐開的。'}),
    ('garden_gate', '後花園入口', '一道月洞門塌了半邊，門楣上的磚雕花鳥被削去了頭，只剩一截截細腳還攀在枝上。門後原是青邪宮的後花園，如今荒草沒膝，草間隱約露出翻倒的石凳與散落的杯盤，彷彿一場宴席散得極其倉促。',
     {'south': 'bronze_path', 'north': 'waste_garden'}, {}),
    ('waste_garden', '荒園', '園中的假山倒了大半，碎石壓著幾株早已枯死的牡丹，枯枝上還掛著褪色的綵帶。石徑兩旁的花圃裏沒有一朵花，只有一叢叢青黑色的野草長得特別茂盛，湊近一聞，泥土裏盡是鐵鏽似的氣味。',
     {'south': 'garden_gate', 'north': 'broken_bridge', 'east': 'poem_gallery'}, {}),
    ('poem_gallery', '題壁長廊', '一條長廊沿著園牆蜿蜒而去，廊柱漆色剝落，半數已經倒下。牆上題滿了詩句與署名，都是當年赴會的各路豪客留下的，墨跡之上卻潑著一道道暗褐色的痕跡，把許多名字蓋得再也認不出來。',
     {'west': 'waste_garden'},
     {'題字': '字跡龍飛鳳舞，認得出的名號裡有幾個你聽說過，都是三十年前就在江湖上銷聲匿跡的人物。'}),
    ('broken_bridge', '斷橋', '一座九曲石橋從中斷成兩截，橋下的荷池早已乾涸，池底的淤泥龜裂成一塊塊硬殼。裂縫之間插著不少刀劍，有的只剩半截，有的連柄帶鞘，東倒西歪地指著天，像一池收不回去的殘荷。',
     {'south': 'waste_garden', 'west': 'banquet_ruin'}, {}),
    ('banquet_ruin', '宴臺遺址', '這裡原本搭著一座宴臺，如今只剩幾根燒得焦黑的樑柱，歪歪斜斜地撐著半片屋頂。臺上的長案翻倒一地，酒罈的碎片混著白骨散在各處，正中一張太師椅卻擺得端端正正，椅背上釘著三柄斷劍。',
     {'east': 'broken_bridge', 'northwest': 'bamboo', 'north': 'pavilion'},
     {'斷劍': '三柄劍都只剩半截，劍柄的樣式各不相同，劍穗早已爛光，看得出原本是三個不同門派的佩劍。'}),
    ('pavilion', '半塌涼亭', '一座八角涼亭塌了半邊，亭頂的琉璃瓦碎了一地，瓦縫裏長出細細的野草。亭中石桌上擺著一局殘棋，棋子被掃落大半，剩下的幾枚還留在原位，彷彿下棋的人起身應敵，就再也沒有回來。',
     {'south': 'banquet_ruin'},
     {'殘棋': '黑子把白子圍得只剩一口氣，下黑子的人卻再也沒有落下最後一手。'}),
    ('bamboo', '竹林', '一片竹林長得密不透風，竹竿上到處是深深淺淺的刀痕，有好幾處被人齊腰削斷，斷口早已發黑。林間小路被倒下的竹子橫七豎八地擋住，腳下積著厚厚一層竹葉，底下不時硌到一截生鏽的鐵器。',
     {'southeast': 'banquet_ruin', 'north': 'stone_yard'}, {}),
    ('stone_yard', '石坪', '一片青石鋪成的空坪，石板大半裂開，縫裏的青苔長得又厚又黑。坪中央焦黑一片，四周散著幾面被劈開的盾牌與折斷的長槍，槍頭全朝著同一個方向，當年的人似乎都在這裏擋著什麼東西。',
     {'south': 'bamboo', 'north': 'wing_room'}, {}),
    ('wing_room', '廂房', '一排廂房沿著院牆排開，門窗全被打爛，屋裏的床榻桌椅翻倒一地。門框上留著幾道又深又長的爪痕，從門楣一直拖到門檻，每一道都比人的手掌還寬，看得出抓它的不是尋常野獸。',
     {'south': 'stone_yard', 'west': 'altar', 'east': 'side_yard'},
     {'爪痕': '爪痕很深，一道一道刮進了木頭裏，邊緣焦黑，像是被什麼滾燙的東西抓過。'}),
    ('side_yard', '偏院', '偏院的圍牆倒了一截，磚石堆成一座小丘，丘上丘下扔滿了各式兵刃，刀、劍、棍、鞭應有盡有。兵刃旁散落著些殘破的衣角，有的繡著門派標記，有的是尋常的勁裝，全被泥水染成了一個顏色。',
     {'west': 'wing_room'}, {}),
    ('altar', '祭壇', '後院的盡頭是一片平整的空地，正中立著一座青石祭壇，壇面刻滿了彎彎曲曲的紋路，正中有一個碗口大的凹槽，槽底積著一層暗紅的舊漬。空地四周聽不見一點蟲聲，腳下的石板隱隱透出一股寒意。',
     {'east': 'wing_room'},
     {'祭壇': '壇側刻著一頭伏地的猛虎，虎口大張，正對著壇面的凹槽。',
      '凹槽': '凹槽大小正好放得下一顆心，看來是拿來獻祭 (sacrifice) 用的。'}),
]

for f, short, long_, ex, det in NEW:
    R[f] = dict(short=short, long=long_, exits=ex, detail=det, outdoors=True, source='新寫')

R['altar']['init'] = [('do_sacrifice', 'sacrifice')]
R['altar']['code'] = r"""/* sacrifice 虎心：把破蠡的虎心（/d/chin/npc/obj/tiger_heart）按進凹槽，重開青邪封鬼之役。
   只要有虎心就能開；戰事進行中要等有結果才能再開，沒有冷卻（使用者指示，2027-01-03）。
   虎心會用掉。醞釀、廣播、開戰都在 /daemon/misc/chin_war_d。 */
int do_sacrifice(string arg)
{
    object me = this_player(), heart;

    if( !arg ) return notify_fail("你要拿什麼獻祭？\n");
    heart = present(arg, me);
    if( !objectp(heart) ) return notify_fail("你身上沒有這樣東西。\n");
""" + guard() + r"""    if( base_name(heart) != "/d/chin/npc/obj/tiger_heart" ) {
        tell_object(me, "你把" + heart->name() + "放進凹槽比了比﹐祭壇上的刻紋一點動靜也沒有。\n");
        return 1;
    }
    if( !WAR_D->can_start() ) {
        tell_object(me, "壇上的刻紋還淌著虎血﹐四下陰風未息﹐這會兒再獻祭也無濟於事。\n");
        return 1;
    }
    destruct(heart);
    WAR_D->start_brew(me, this_object());
    return 1;
}
"""


def exits_block(ex):
    lines = ['    set("exits", ([']
    for d, t in ex.items():
        lines.append('        "%s" : %s,' % (d, '"%s"' % t if t.startswith('/') else '__DIR__"%s"' % t))
    lines.append('    ]));')
    return '\n'.join(lines)


def room_file(f, r):
    out = ['// /d/chin/garden/%s.c — %s（青邪宮後花園，%s）。设计文件：docs/AREA_CHIN_WAR.md；由 tools/build_chin_garden.py 產生。'
           .replace('设计', '設計') % (f, r['short'], r['source']), '',
           '#include <ansi.h>', '#include <room.h>', '', 'inherit ROOM;', '']
    if r.get('code'):
        out += ['#define WAR_D "%s"' % WAR_D, '#define GATE_SECS 600    // 石門開著的時間（秒）', '']
    if r.get('init'):
        out += ['void init()', '{', '    ::init();']
        out += ['    add_action("%s", "%s");' % (fn, v) for fn, v in r['init']]
        out += ['}', '']
    if r.get('code'):
        out += [r['code'].rstrip('\n'), '']
    out += ['void create()', '{', '    set("short", "%s");' % r['short'], '    set("long", @LONG', r['long'], 'LONG', '    );']
    for k, v in r.get('detail', {}).items():
        out.append('    set("detail/%s", "%s");' % (k, lpc(v)))
    out.append(exits_block(r['exits']))
    if r.get('objects'):
        out.append('    set("objects", ([')
        out += ['        "%s" : %d,' % (o, c) for o, c in r['objects'].items()]
        out.append('    ]));')
    if r.get('outdoors'):
        out.append('    set("outdoors", "chin");')
    out += ['    set("chin_garden", 1);    // 戰事的鬼物不進後花園', '    set("map/area", "青邪宮");',
            '    set("map/layer", "後花園");', '    setup();']
    if not r.get('code') and not r.get('init'):
        out.append('    replace_program(ROOM);')
    out += ['}', '']
    return '\n'.join(out)


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    for f, r in R.items():
        (OUT / (f + '.c')).write_text(room_file(f, r), encoding='utf-8')
    print('wrote', len(R), 'rooms to', OUT)


if __name__ == '__main__':
    main()
