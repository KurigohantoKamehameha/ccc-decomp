#include "game/effect_model.h"

extern "C" void EffectModel_ClearVisible(EffectModel *s)
{
    s->visible = 0;
}
