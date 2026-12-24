#include "game/effect_render_funcs.h"
#include "game/psp_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int g_EffectColor;

void EffectRender_ResetColor(void)
{
    g_EffectColor = -1;
    sceGuColor(0);
}

#ifdef __cplusplus
}
#endif
