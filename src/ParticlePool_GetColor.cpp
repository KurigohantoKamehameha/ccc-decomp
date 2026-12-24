#include "game/particle_pool_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

int ParticlePool_GetColor(short arg0)
{
    int temp_v0;
    int var_v0;

    temp_v0 = ParticlePool_GetMatrix(arg0);
    var_v0 = 0;
    if (temp_v0 != 0) {
        var_v0 = temp_v0 + 0x40;
    }
    return var_v0;
}

#ifdef __cplusplus
}
#endif
