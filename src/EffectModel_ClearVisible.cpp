#include "game/effect_model.h"

extern "C" void EffectModel_ClearVisible(EffectModel *effectModel)
{
    effectModel->visible = 0;
}
