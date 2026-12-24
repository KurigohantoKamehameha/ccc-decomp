#include "game/model.h"
#include "game/effect_model.h"

extern "C" void EffectModel_SetSpeed(EffectModel *p0, float x0)
{
    if (p0 == 0) {
        return;
    }
    ((Model *)p0->model)->speed = (x0 * 2.0f);
    ((Model *)p0->model)->uvSpeed = (x0 * 2.0f);
    ((Model *)p0->model)->materialSpeed = (x0 * 2.0f);
    return;
}
