#include "game/effect_track_pool_funcs.h"
#include "game/effect_track_pool_globals.h"

extern "C" {

int EffectTrackPool_Get(int arg0)
{
    int var_v0;
    int new_var;
    new_var = ((short)arg0) * 0x4C;
    var_v0 = 0;
    if ((((short)arg0) >= 0) && (((short)arg0) < (*((int *)(((signed char *)(&g_EffectTrackPool)) + 4))))) {
        var_v0 = (*((int *)(((signed char *)(&g_EffectTrackPool)) + 0))) + new_var;
    }
    return var_v0;
}
}
