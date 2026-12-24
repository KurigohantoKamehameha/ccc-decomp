#include "game/model.h"
#include "game/effect_model.h"
#include "game/effect_model_funcs.h"

void EffectModel_SetAlpha(EffectModel *effectModel, float v)
{
    if (effectModel) {
        struct Model *t = ((struct Model *)effectModel->model);
        t->flags |= 0x40;
        t->alpha = (int)(v * 255.0f);
    }
}
