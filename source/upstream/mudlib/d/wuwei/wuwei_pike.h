// d/wuwei/wuwei_pike.h — 武威軍營的人平時就配武威槍法（使用者指示，2026-12-22）。
// 等級照主修算法：人物等級 ×3、最高 200；放在 PINGYANG_WAR_BOOST 之後、setup() 之前，
// 平陽密函事件提升後的等級也照算。
#define WUWEI_PIKE { \
    int _wp = query_level() * 3; \
    if( _wp > 200 ) _wp = 200; \
    set_skill("wuwei_pike", _wp); \
    map_skill("twohanded pike", "wuwei_pike"); \
    map_skill("parry", "wuwei_pike"); \
}
