#include "game/particle_pool_funcs.h"
#include "game/particle_pool_globals.h"

extern "C" {

int ParticlePool_Get(int arg0)
{
    int new_var;
    if ((((short)arg0) >= 0) && (((short)arg0) < (*((int *)(((signed char *)(&g_ParticlePool)) + 4))))) {
        new_var = *((int *)(((signed char *)(&g_ParticlePool)) + 0));
        return new_var + (((short)arg0) * 0x250);
    }
    return 0;
}
}
