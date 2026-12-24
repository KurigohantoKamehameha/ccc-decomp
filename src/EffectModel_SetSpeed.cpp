#include "game/model.h"
#include "game/effect_model.h"
#include "game/effect_model_funcs.h"

void EffectModel_SetSpeed(EffectModel *effectModel, float x0, float arg2)
{
    if (effectModel == 0) {
        return;
    }
    ((Model *)effectModel->model)->speed = (x0 * 2.0f);
    ((Model *)effectModel->model)->uvSpeed = (x0 * 2.0f);
    ((Model *)effectModel->model)->materialSpeed = (x0 * 2.0f);
    return;
}
