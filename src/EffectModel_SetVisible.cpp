#include "game/effect_model.h"

extern "C" void EffectModel_SetVisible(EffectModel *s, unsigned char x)
{
    s->visible = x;
}
