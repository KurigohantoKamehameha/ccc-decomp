#include "game/emitter_funcs.h"
#include "game/particle_funcs.h"
#include "game/particle_list_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

void Emitter_DrawScreenParticles(int arg0, int arg1)
{
    int temp_s2;
    int var_a0;

    temp_s2 = arg0 + 0xE0;
    var_a0 = (int)ParticleList_First((ParticleList *)temp_s2);
    if (var_a0 != 0) {
        do {
            Particle_DrawScreen((void *)var_a0, (Emitter *)arg0, arg1);
            var_a0 = (int)ParticleList_Next((ParticleList *)temp_s2);
        } while (var_a0 != 0);
    }
}

#ifdef __cplusplus
}
#endif
