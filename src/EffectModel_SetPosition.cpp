#include "game/effect_model.h"

extern "C" int sceVfpuMemcpy(int, int, int);

extern "C" int EffectModel_SetPosition(EffectModel *p0, int p1)
{
    int r0 = sceVfpuMemcpy((((int)p0->model) + 640), p1, 0xC);
    return r0;
}
