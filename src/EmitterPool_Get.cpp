#include "game/emitter_pool_funcs.h"
#include "game/emitter_pool_globals.h"

extern "C" {

int EmitterPool_Get(int arg0)
{
    int new_var;
    int var_v0;
    var_v0 = 0;
    new_var = ((short)arg0) * 0xFC;
    if ((((short)arg0) >= 0) && (((short)arg0) < (*((int *)(((signed char *)(&g_EmitterPool)) + 4))))) {
        var_v0 = (*((int *)(((signed char *)(&g_EmitterPool)) + 0))) + new_var;
    }
    if (0) {
    }
    return var_v0;
}
}
