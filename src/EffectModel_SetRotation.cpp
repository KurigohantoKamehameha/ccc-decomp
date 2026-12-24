#include "game/effect_model.h"

extern "C" int sceVfpuMemcpy(int, int, int);

extern "C" void EffectModel_SetRotation(EffectModel *effectModel, Mat44A *p1)
{
    sceVfpuMemcpy((((int)effectModel->model) + 576), (int)p1, 0x40);
}
