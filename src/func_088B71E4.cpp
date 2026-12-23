#include "game/vec.h"

extern "C" void func_088B7278(void *, void *, struct Vec4 *);
extern "C" void func_088B71E4(void *a, void *b, struct Vec2 *p){ struct Vec4 v; v.x = p->x; v.y = p->y; v.z = 0.0f; func_088B7278(a, b, &v); }
