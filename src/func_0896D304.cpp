#include "game/vec.h"

struct O { char pad[0x120]; Vec3 v; };
extern "C" O *func_0895B31C(void);
extern "C" void func_0896D304(float f){ O *o = func_0895B31C(); if (o) { Vec3 t; t.x = f; t.y = f; t.z = f; o->v = t; } }
