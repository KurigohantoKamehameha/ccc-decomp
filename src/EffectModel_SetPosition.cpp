#include "game/effect_model.h"
#include "game/effect_model_funcs.h"
#include "game/vfpu_funcs.h"

void EffectModel_SetPosition(EffectModel *effectModel, Vec3 *p1)
{
    sceVfpuMemcpy((unsigned int *)(((int)effectModel->model) + 640), (const unsigned int *)p1, 0xC);
}
