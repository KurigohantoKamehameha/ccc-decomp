#include "game/effect_render_funcs.h"

extern "C" int EffectTexture_ClearCurrent();

int EffectRender_ClearTexture(void)
{
    return EffectTexture_ClearCurrent();
}
