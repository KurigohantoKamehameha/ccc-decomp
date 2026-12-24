#include "game/effect_model.h"
#include "game/effect_model_funcs.h"

void EffectModel_SetVisible(EffectModel *effectModel, unsigned char x)
{
    effectModel->visible = x;
}
