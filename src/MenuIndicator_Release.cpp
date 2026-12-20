#include "game/funcs.h"
struct V { float x, y, z, w; };
extern "C" void func_088B7470(void *, struct V *);
extern "C" void MenuIndicator_Release(void *s){ struct V v; v.x = 0.0f; v.y = 0.0f; func_088B7470(s, &v); Layout_Release(s); }
