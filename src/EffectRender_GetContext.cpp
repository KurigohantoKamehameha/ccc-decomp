#include "game/effect_render_funcs.h"

extern "C" char g_EffectRenderContext[];

void *EffectRender_GetContext(void)
{
    return g_EffectRenderContext;
}
