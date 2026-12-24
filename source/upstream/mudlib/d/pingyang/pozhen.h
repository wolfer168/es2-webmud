// d/pingyang/pozhen.h — 平陽寨的人配破陣兵技（設計見 docs/martial_arts/平陽寨_破陣兵技.md）。
// 等級照主修算法：人物等級 ×3、最高 200；放在 PINGYANG_WAR_BOOST 之後、setup() 之前，
// 事件提升後的等級也照算。usages 是這個人拿兵器的握法，再加上招架。
#define PINGYANG_POZHEN(usages) { \
    int _pz = query_level() * 3; \
    if( _pz > 200 ) _pz = 200; \
    set_skill("pozhen-arms", _pz); \
    foreach(string _u in usages + ({ "parry" })) map_skill(_u, "pozhen-arms"); \
}
