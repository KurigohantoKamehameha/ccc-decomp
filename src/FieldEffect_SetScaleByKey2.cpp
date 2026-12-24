#include "game/vec.h"

struct O { char pad[0x120]; Vec3 scale; };
extern "C" O *FieldEffect_FindByKey2(void);
extern "C" void FieldEffect_SetScaleByKey2(float f){ O *o = FieldEffect_FindByKey2(); if (o) { Vec3 t; t.x = f; t.y = f; t.z = f; o->scale = t; } }
