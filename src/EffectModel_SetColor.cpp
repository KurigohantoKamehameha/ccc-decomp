#include "game/model.h"
#include "game/effect_model.h"
#include "game/effect_model_funcs.h"

void EffectModel_SetColor(EffectModel *effectModel, int v)
{
    if (effectModel) {
        struct Model *u = ((struct Model *)effectModel->model);
        u->color = v;
        u->flags |= 0x80;
    }
}
