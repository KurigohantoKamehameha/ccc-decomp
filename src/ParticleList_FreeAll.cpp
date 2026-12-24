#include "game/particle_list_funcs.h"
#include "game/particle_pool_funcs.h"

extern "C" {
void ParticleList_FreeAll(void *arg0, int arg1, int arg2, int arg3)
{
    short var_s1;
    int new_var;
    short var_s2;
    var_s1 = *((short *)(((signed char *)arg0) + 6));
    if (var_s1 >= 0) {
        var_s2 = var_s1;
        do {
            new_var = (int)var_s2;
            var_s1 = *((short *)(((signed char *)ParticlePool_Get((int)var_s1)) + 0x240));
            ParticlePool_Free(new_var);
            var_s2 = var_s1;
        } while (var_s1 >= 0);
    }
    *((short *)(((signed char *)arg0) + 6)) = -1;
    *((short *)(((signed char *)arg0) + 8)) = -1;
    *((short *)(((signed char *)arg0) + 0xA)) = 0;
}
}
