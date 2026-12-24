#include "game/effect_model.h"

extern "C" int sceVfpuMemcpy(int, int, int);

extern "C" int EffectModel_SetRotation(EffectModel *p0, int p1)
{
    int r0 = sceVfpuMemcpy((((int)p0->model) + 576), p1, 0x40);
    return r0;
}
