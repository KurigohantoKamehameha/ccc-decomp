#include "game/emitter_funcs.h"
#include "game/particle_list_funcs.h"

#define NULL 0

#ifdef __cplusplus
extern "C" {
#endif

int Emitter_HasParticle(int arg0, short arg1)
{
    int temp_s0;
    void *var_a0;

    if (arg1 >= 0) {
        temp_s0 = arg0 + 0xE0;
        var_a0 = ParticleList_First((ParticleList *)temp_s0);
        if (var_a0 != NULL) {
        loop_2:
            if (arg1 != (*(short *)((char *)var_a0 + 0x23E))) {
                var_a0 = ParticleList_Next((ParticleList *)temp_s0);
                if (var_a0 == NULL) {
                    return 0;
                }
                goto loop_2;
            }
            return 1;
        }
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
