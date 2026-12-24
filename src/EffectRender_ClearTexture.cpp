#include "game/effect_render_funcs.h"

extern "C" int EffectTexture_ClearCurrent();

void EffectRender_ClearTexture(void)
{
    EffectTexture_ClearCurrent();
}
