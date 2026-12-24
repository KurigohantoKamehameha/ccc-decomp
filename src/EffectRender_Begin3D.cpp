#include "game/effect_render_funcs.h"

void EffectRender_Begin3D(void)
{
    EffectRender_ClearTexture();
    EffectRender_SetProjection(0);
}
