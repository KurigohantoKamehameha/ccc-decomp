#include "game/model.h"
#include "game/effect_model.h"
#include "game/effect_model_funcs.h"

void EffectModel_SetScale(EffectModel *effectModel, float x, float y, float z)
{
    struct Model *t = ((struct Model *)effectModel->model);
    t->position.x = x;
    t->position.y = y;
    t->position.z = z;
}
