#include "game/vec.h"

extern "C" void sceVfpuScalarAtan2(float, float);
extern "C" void func_08919A54(struct Vec3 *v){ sceVfpuScalarAtan2(v->x, v->z); }
