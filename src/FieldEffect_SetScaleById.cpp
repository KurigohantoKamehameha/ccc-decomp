#include "game/vec.h"

struct O { char pad[0x120]; Vec3 scale; };
extern "C" O *FieldEffect_FindById(void);
extern "C" void FieldEffect_SetScaleById(float f){ O *o = FieldEffect_FindById(); if (o) { Vec3 t; t.x = f; t.y = f; t.z = f; o->scale = t; } }
