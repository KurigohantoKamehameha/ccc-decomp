#include "game/funcs.h"
#include "game/vec.h"

extern "C" void func_088B7470(void *, struct Vec4 *);
extern "C" void MenuIndicator_Release(void *s){ struct Vec4 v; v.x = 0.0f; v.y = 0.0f; func_088B7470(s, &v); Layout_Release(s); }
