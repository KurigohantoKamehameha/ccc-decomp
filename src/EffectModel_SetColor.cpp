#include "game/model.h"
#include "game/effect_model.h"

extern "C" void EffectModel_SetColor(struct EffectModel *t, int v)
{
    if (t) {
        struct Model *u = ((struct Model *)t->model);
        u->color = v;
        u->flags |= 0x80;
    }
}
