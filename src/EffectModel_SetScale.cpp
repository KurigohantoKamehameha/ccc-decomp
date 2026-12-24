#include "game/model.h"
#include "game/effect_model.h"

extern "C" void EffectModel_SetScale(struct EffectModel *s, float x, float y, float z)
{
    struct Model *t = ((struct Model *)s->model);
    t->position.x = x;
    t->position.y = y;
    t->position.z = z;
}
