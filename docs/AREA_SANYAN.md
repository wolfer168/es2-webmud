# 三煙谷（d/sanyan）、靈雲觀（d/lingyun）與星光指環（岩心）任務

康平村谷口往北的山谷，谷底往東上山是茅山三觀之一的靈雲觀。設計頁：專案檔案 `sanyan/design/index.html`
（第五版，使用者確認，2027-01-02；房間敘述在 `sanyan/design/src/rooms_text.py`，任務台詞在 `quest_text.py`）。

## 位置與舊站資料

- 舊站三煙谷只留下三間原文：三煙谷、煙口、廢棄驛館（es2_pal〈ES2-Quest〉星光指環那段）。
  靈雲觀留下書庫（張正弦）、倉庫（張陣）兩間原文（japentery〈茅山步法〉、es2_pal〈趙欽差--陸四爺〉）。
- 使用者定案的走法（2027-01-02）：谷口 n 谷底山道（通道）、n 谷底山道（3 隻野狼）、nw 谷底山道（3 隻）、
  n 谷底山道（5 隻）、n 谷底；谷底 nw 三煙谷、e 山道（靈雲觀山腳，〈職業師父的位置〉「山道有 eastup 就是靈雲觀山腳」）。
- 三煙谷舊文的「往西南則通往谷底」改成「往東南」，配合舊站出口 southeast；刪一個「的」讓標點不凸出。
- 全區域圖：三煙谷畫在康平村右邊（野外格），靈雲觀再往右（門派格）。

## 房間

三煙谷（`map/area` 三煙谷，15 間）：

| 檔案 | 名稱 | 來源 | 出口 | 人物 |
|---|---|---|---|---|
| `valley_road1.c` | 谷底山道 | 新寫 | south 康平村谷口、north |  |
| `valley_road2.c` | 谷底山道 | 新寫 | south、northwest | 野狼 ×3 |
| `valley_road3.c` | 谷底山道 | 新寫 | southeast、north | 野狼 ×3 |
| `valley_road4.c` | 谷底山道 | 新寫 | south、north 谷底 | 野狼 ×5 |
| `valley_bottom.c` | 谷底 | 新寫 | south、northwest 三煙谷、northeast 山徑、east 山道 |  |
| `sanyan.c` | 三煙谷 | 舊站原文 | southeast 谷底、northwest 石階、enter 煙口（也可 enter 山縫） |  |
| `smoke_vent.c` | 煙口 | 舊站原文 | southwest 三煙谷 | 岩獸 |
| `stone_steps.c` | 石階 | 新寫 | southeast、northwest 石穴 |  |
| `gold_cave.c` | 石穴 | 新寫（謠傳的金礦廢洞） | southeast |  |
| `hill_trail1.c`、`hill_trail2.c` | 山徑 | 新寫 | 谷底 ne、n、se 驛館前 |  |
| `post_front.c` | 驛館前 | 新寫 | northwest、enter 廢棄驛館 |  |
| `post_house.c` | 廢棄驛館 | 舊站原文（「但是」改「但」） | out、east 驛館後院 | 李璐雯（帶岩心的人進來才出現） |
| `post_yard.c` | 驛館後院 | 新寫 | west |  |
| `mountain_road.c` | 山道 | 新寫 | west 谷底、eastup 靈雲觀石徑 |  |

靈雲觀（`map/area` 靈雲觀，9 間）：石徑 `ly_steps`、山門 `ly_gate`、練功場 `ly_yard`（木樁假人 ×4、道童 ×2）、
中庭 `ly_court`（靈雲觀弟子 ×2）、東廊 `ly_corridor`、倉庫 `ly_storeroom`（舊站原文，張陣）、正殿前 `ly_terrace`、
書庫 `ly_library`（舊站原文，張正弦，**唯一的安全區**，使用者指示）、正殿 `ly_hall`（從正殿前 enter，林正陽）。

## 人物與物品

| 誰／甚麼 | 檔案 | 說明 |
|---|---|---|
| 野狼 | `sanyan/npc/wild_wolf` | 野獸強度 5，主動攻擊 |
| 岩獸 | `sanyan/npc/cave_beast` | 野獸強度 8，主動攻擊，可支解；身上帶岩心 |
| 岩心 | `sanyan/npc/obj/rock_core` | `sanyan_rock_core`；老和尚淨化萬骨枯心得到的會另外標 `bonze_core` |
| 李璐雯 | `sanyan/npc/lee_lu_wen` | 黑衣老人的女兒，不常駐，兩分鐘沒人給岩心就自己走 |
| 星光指環、舊銀髮簪、蝶舞 | `sanyan/npc/obj/` | 從 `custom/` 搬來；星光指環的四神印記重置天賦不做（系統面） |
| 濁魚珠 | `snow/npc/obj/zhuoyu_ring` | 黑衣老人給 |
| 旱魃簪 | `shuiyue/npc/obj/hanba_hairpin` | 余天山給 |
| 林正陽 | `lingyun/npc/lin_zheng_yang` | 從孟家莊小客棧搬回正殿 |
| 張正弦、張陣、靈雲觀弟子、道童 | `lingyun/npc/` | 張正弦教茅山步法；張陣的趙欽差線之後另做 |
| 木樁假人 | `/d/npc/stake` | 從 `d/wuwei/npc/` 搬出來兩區共用 |

任務人物都設 `no_slave`。

## 星光指環（岩心）任務

共用進度與說話節奏在 `sanyan/npc/star_quest.h`，進度記在玩家的 `sanyan_star/step`。
玩家說的話裡有關鍵字（女娃、女兒，或上一站的人名）就接話，台詞照舊站原句。

1. 黑衣老人（雪亭鎮鄉校，只認這一位）：玩家走進來自己開口。
2. 白衣女子（雪亭鎮破舊大宅正廳）→ 3. 素衣女子（雪山山頂）→ 4. 楊子陵（五堂鎮涼亭）→ 5. 梅嵐武（冷梅莊前院）
   → 6. 應曉天（龍安聽湖別院客房）→ 7. 劉景華（龍安破舊民房，只嘲笑）→ 8. 回應曉天（新寫一句，叫你再去問）
   → 9. 劉景華說實話 → 10. 龍卿（龍安花園）→ 11. 聶晟（李家村醫館）→ 12. 李勇（李家村木屋）開價
   → 13. 給李勇五十兩黃金，他說出三煙谷的岩獸與廢棄驛館（舊站「迷霧森林」改三煙谷）。
3. 殺岩獸拿岩心，帶著岩心走進廢棄驛館，李璐雯牽馬進來；把岩心交給她。
4. 結局（使用者定案，2027-01-02）：一半機率掉星光指環、一半掉舊銀髮簪，進度清掉可以再走；不限次數。
   舊銀髮簪交給黑衣老人換濁魚珠，交給余天山（水月村）換旱魃簪。「消失在夜色之中」改「消失在山徑盡頭」。
5. 老和尚那條線（咒文葫蘆第四道、萬骨枯心）只做最後一步：李璐雯收到 `bonze_core` 的岩心就給蝶舞。
   前面等衛國鎮與鬼洞做好再接。

## 茅山步法（mao-shan steps）

- 技能檔 `daemon/skill/mao-shan_steps.c`，說明檔 `help mao-shan steps`；茅山三觀共通的閃躲，練成 10 級，沒有特技。
- 茅山弟子（茅山法術 6 以上、還沒學過）走進書庫，張正弦請人幫忙整理書籍（舊站原句）；答應（說「好」「可以」「沒問題」）
  之後 `organize 書籍`，摔一跤就學會。舊站的「( organize 書籍 )」提示改放在 `look 書架`。

## 其他

- 康平村谷口開 north（`d/kangping/valley_mouth.c`）。
- 網頁地圖 `web/world_static_map.json` 加 24 個節點；`web/world_area_map.json` 加三煙谷、靈雲觀。
- 測試 `tests/test_area_sanyan.py`。
