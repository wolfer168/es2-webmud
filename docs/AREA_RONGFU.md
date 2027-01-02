# 榮府（d/rongfu）設計文件

官宦世家榮家的府邸，在天山東邊。設計頁：專案檔案 `rongfu/design/index.html`（第三版，使用者確認，2027-01-02）。

## 位置與舊站資料

- 舊站〈ES2 地圖（大略相對位置）Mar 2014〉（`reference/es2_records/es2tips/2014-03-15-ES2-地圖-大略相對位置-Mar-2014.txt`）把「榮府／神域」畫在天山東側；
  渾沌獸攻略把榮府和兆隱縣、天山、龍安並列成獨立的區域。舊站沒有留下房間敘述與路線，只知道丹房在榮世國那裡「S 2E」。
- 使用者定案（2027-01-02）：從風城東街（`d/fengcheng/east_street2.c`，L16）往東開一條官道，沿天山南麓、過石橋到榮府，不經天山霧海。
  東街敘述補一句城牆上的便門（「牆根下長著幾叢野草」改成「牆上開著一道供車馬出入的便門」），讓往東的出口有來由。
- 全區域圖：榮府畫在天山右邊（城鎮格），官道從風城下緣拉過去（`web/world_area_map.json`）。
- 殺業攻略〈ES2 鍛鍊 殺業〉：「榮府：進補好地方……注意不要殺到 manager 之類的（quest）」，所以府裡放一批可以打的護院、家丁、丫鬟；總管歐陽鐘是任務人物。
- 練功攻略：「榮府：內院門口有一個 buddha（石佛像），算是耐打好練，又相對安全的地方」。

## 房間（`map/area`：榮府）

網頁地圖座標接在風城東街 (6,-10) 的東邊。出口都是一般方向，沒有指令出入。

| 檔案 | 名稱 | 來源 | 出口 | 人物 |
|---|---|---|---|---|
| `east_road1.c` | 東郊官道 | 新寫 | west 風城東街、east 天山南麓 |  |
| `east_road2.c` | 天山南麓 | 新寫 | west 東郊官道、east 三孔石橋 |  |
| `east_road3.c` | 三孔石橋 | 新寫 | west 天山南麓、east 榮府門前 |  |
| `front_road.c` | 榮府門前 | 新寫 | west 三孔石橋、north 榮府大門 |  |
| `gate.c` | 榮府大門 | 新寫 | south 榮府門前、north 前院 | 護院 ×2 |
| `front_yard.c` | 前院 | 新寫 | south 榮府大門、north 大廳、east 東廊、west 西廊 | 家丁 ×2 |
| `hall.c` | 大廳 | 新寫 | south 前院、north 內院門口 | 榮世國 |
| `east_corridor.c` | 東廊 | 新寫 | west 前院、east 丹房 |  |
| `alchemy_room.c` | 丹房 | 舊站原文（全文引用） | west 東廊 | 歐陽鐘 |
| `west_corridor.c` | 西廊 | 新寫 | east 前院、west 英雄樓 |  |
| `hero_tower.c` | 英雄樓 | 新寫 | east 西廊 | 駱雲飛、江湖豪客 |
| `inner_gate.c` | 內院門口 | 新寫 | south 大廳、north 內院 | 石佛像 |
| `inner_yard.c` | 內院 | 新寫 | south 內院門口、east 後花園 | 丫鬟 ×2 |
| `garden.c` | 後花園 | 新寫 | west 內院 | 麗雪行 |

## 人物

| 人物 | 檔案 | 設定 |
|---|---|---|
| 榮世國 | `npc/rong_shi_guo.c`（從 `custom/legacy_npc/` 搬來） | 人類、武者 60 級、強度 A（使用者定案）；no_slave。漢玉戒指、蟠龍朝服、綠玉頂戴、冥魔杖（唯一）；冥魔杖還在別人手上時改拿龍頭柺（照蔚楓的寫法） |
| 歐陽鐘 | `npc/ou_yang_zhong.c` | 榮府總管；平民 20 級、強度 C；no_slave。舊站 Ou yang zhong |
| 「折花手」麗雪行 | `npc/li_xue_xing.c` | 人類、女、武者 50 級、強度 A；ID 照舊站 `li xue xing`（麗拼 li，已補姓氏表）。繡花旗袍、針織手套、束腰帶、繡花鞋 |
| 「屠龍虎」駱雲飛 | `npc/ro_uen_fei.c` | 人類、武者 50 級、虎刀門、強度 A；ID `ro uen fei`。舊站戴戰帽、拿巨刀（雙手） |
| 護院 ×2 | `npc/manor_guard.c` | 武者 25 級、強度 C；單刀 |
| 家丁 ×2 | `npc/manor_servant.c` | 平民 10 級、強度 C |
| 丫鬟 ×2 | `npc/maid.c` | 平民 5 級、強度 C |
| 江湖豪客 | `npc/bold_guest.c` | 武者 30 級、強度 C；匕首 |
| 石佛像 | `npc/stone_buddha.c` | 練武假人（繼承 `/feature/npc/dummy`，見 `docs/NPC_DUMMY.md`） |

## 裝備搬移（`adm/etc/moved_paths` 已登記）

| 物品 | 舊路徑 | 新路徑 | 原因 |
|---|---|---|---|
| 蟠龍朝服、綠玉頂戴、冥魔杖、龍頭柺 | `custom/armor/…`、`custom/weapon/staff/…` | `d/rongfu/npc/obj/` | 只有榮世國用 |
| 巨刀 | `custom/weapon/blade/colosus_blade` | `d/rongfu/npc/obj/` | 只有駱雲飛用 |
| 針織手套、繡花鞋 | `custom/armor/hand/…`、`custom/armor/feet/…` | `d/rongfu/npc/obj/` | 只有麗雪行用 |
| 戰帽 | `d/lee/npc/obj/war_hat` | `d/npc/obj/war_hat` | 李家村西門智也戴 |
| 繡花旗袍 | `d/wutang/npc/obj/embroidery_dress` | `d/npc/obj/embroidery_dress` | 五堂鎮小桃也穿 |
| 束腰帶 | `d/chin/npc/obj/girl_girth` | `d/npc/obj/girl_girth` | 青邪宮王機也繫 |

## 之後要接上的任務（這次沒做）

- 冷梅莊劍士進階：古大叔 → 楊子陵 → 雪山蛇膽 → 歐陽鐘（五十兩黃金）→ 九轉冰心丹 → 梅夫人 → 寒梅玉珮 → 梅影風。
- 趙欽差 → 錢富貴 → 歐陽鐘：「榮老爺子的心病需要岩心」，給化屍粉（`reference/es2_records/es2_pal/ES2-Quest.txt`）。
- 藥杵交給歐陽鐘，換天神回夢丹、三色蘭與俠客帖（`es2_pal/ES2.txt`）。
- 冥王勾玉交給榮世國（乾坤三轉線）；黑道仇恨找「榮府老大」化解。
- 公孫無機要的戰帽：舊站紀錄寫「榮府英雄樓。駱雲飛？」。

## 驗證

- `tests/test_area_rongfu.py`：房間數、出口互通、丹房走法、敘述版面、人物設定、搬家登記、網頁地圖。
- `python3 tools/check_item_placement.py`：0 處、0 件；`python3 tools/check_big5_text.py`：0 處。
- 本機編好 neolith 開機，逐一 `load_object` 榮府 14 間房、9 個人物、7 件裝備與受影響的風城東街、小桃、西門智、王機，全部載入成功；
  房間 reset 後人物都在、裝備都穿上（冥魔杖在身上）。
