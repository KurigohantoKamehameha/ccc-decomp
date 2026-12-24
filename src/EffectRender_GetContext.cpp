#include "game/effect_render_funcs.h"
#include "game/effect_render_globals.h"

void *EffectRender_GetContext(void)
{
    return ((char *)&g_EffectRenderContext);
}
