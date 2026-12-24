#include "game/effect_render_funcs.h"
#include "game/psp_funcs.h"
#include "game/effect_globals.h"

#ifdef __cplusplus
extern "C" {
#endif

void EffectRender_ResetColor(void)
{
    g_EffectColor = -1;
    sceGuColor(0);
}

#ifdef __cplusplus
}
#endif
