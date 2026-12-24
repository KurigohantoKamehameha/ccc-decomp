#include "game/effect_model.h"
#include "game/effect_model_funcs.h"
#include "game/vfpu_funcs.h"

void EffectModel_SetRotation(EffectModel *effectModel, Mat44A *p1)
{
    sceVfpuMemcpy((unsigned int *)(((int)effectModel->model) + 576), (const unsigned int *)p1, 0x40);
}
