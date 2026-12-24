#include "game/particle_pool_funcs.h"

int ParticlePool_GetMatrixOrNull(int p0)
{
    int ret;
    int r0 = ParticlePool_GetMatrix(((p0 << 16) >> 16));
    if (r0 != 0) {
        ret = r0;
    } else {
        ret = 0x0;
    }
    return ret;
}
