#include "game/effect_model.h"

extern "C" int sceVfpuMemcpy(int, int, int);

extern "C" void EffectModel_SetPosition(EffectModel *effectModel, Vec3 *p1)
{
    sceVfpuMemcpy((((int)effectModel->model) + 640), (int)p1, 0xC);
}
