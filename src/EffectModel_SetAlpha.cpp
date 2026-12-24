#include "game/model.h"
#include "game/effect_model.h"

extern "C" void EffectModel_SetAlpha(struct EffectModel *s, float v)
{
    if (s) {
        struct Model *t = ((struct Model *)s->model);
        t->flags |= 0x40;
        t->alpha = (int)(v * 255.0f);
    }
}
