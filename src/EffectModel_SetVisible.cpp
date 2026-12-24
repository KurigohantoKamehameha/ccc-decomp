#include "game/effect_model.h"

extern "C" void EffectModel_SetVisible(EffectModel *effectModel, unsigned char x)
{
    effectModel->visible = x;
}
