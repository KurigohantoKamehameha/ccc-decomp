#include "game/effect_screen_funcs.h"
#include "game/effect_system_funcs.h"
#include "game/effect_system_globals.h"

#ifdef __cplusplus
extern "C" {
#endif

void EffectSystem_SetWorkBuffer(int arg0)
{
    if ((*(int *)((char *)(&g_EffectSystem) + 0)) & 1) {
        (*(int *)((char *)(&g_EffectSystem) + 4)) = arg0;
        EffectScreen_SetWorkBuffer(arg0);
    }
}

#ifdef __cplusplus
}
#endif
