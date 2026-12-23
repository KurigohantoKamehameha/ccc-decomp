#include "game/vec.h"

extern "C" void func_088B77D0(void *, void *, struct Vec4 *);
extern "C" void func_088B779C(void *a, void *b, struct Vec2 *p){ struct Vec4 v; v.x = p->x; v.y = p->y; v.z = 0.0f; func_088B77D0(a, b, &v); }
