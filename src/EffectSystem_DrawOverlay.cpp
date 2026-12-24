#include "game/effect_lists_funcs.h"
#include "game/effect_render_funcs.h"
#include "game/effect_system_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
int EffectRender_Begin();
extern int g_EffectSystem;

void EffectSystem_DrawOverlay(void)
{
    EffectRender_Begin();
    if (g_EffectSystem & 8) {
        EffectLists_DrawOverlay(1);
    } else {
        EffectLists_DrawOverlay(0);
    }
    EffectRender_End();
}

#ifdef __cplusplus
}
#endif
