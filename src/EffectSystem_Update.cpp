#include "game/effect_lists_funcs.h"
#include "game/effect_system_funcs.h"
#include "game/screen_break_funcs.h"
#include "game/effect_system_globals.h"

#ifdef __cplusplus
extern "C" {
#endif

void EffectSystem_Update(float arg0)
{
    int temp_a0;
    int temp_a1;

    if (!(g_EffectSystem & 0x40) &&
        ((temp_a1 = g_EffectSystem & 4, temp_a0 = g_EffectSystem & 8, (temp_a1 != 0)) || (temp_a0 != 0)) &&
        (EffectLists_GetCount(temp_a0, temp_a1) != 0)) {
        EffectLists_Update(arg0);
    }
    ScreenBreak_Update();
}

#ifdef __cplusplus
}
#endif
