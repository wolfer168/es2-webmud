// std/martial_art.h — 新版武功引擎（std/martial_art.c）special_hit() 的旗標
#define HIT_MUST     1   // 不能閃躲、格擋（防具照樣減傷）
#define HIT_NO_ARMOR 2   // 不扣防具
#define HIT_SILENT   4   // 不顯示敘述與體力狀態，由武功自己顯示
#define HIT_NO_PARRY 8   // 可以閃躲，但不能格擋（防具照樣減傷）
