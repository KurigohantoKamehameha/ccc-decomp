#include "game/emitter_funcs.h"
#include "game/particle_funcs.h"
#include "game/particle_list_funcs.h"

extern "C" {
void ParticleList_RemoveCurrent(short *param_1);

void Emitter_UpdateParticles(Emitter *emitter)
{
    int iVar1;
    int iVar2;

    iVar2 = ((int)emitter) + 0xe0;
    iVar1 = (int)ParticleList_First((ParticleList *)((unsigned short *)iVar2));
    if (iVar1 != 0) {
        do {
            Particle_Update((void *)iVar1, emitter);
            if ((*(char *)(iVar1 + 0x23c) & 2) != 0) {
                ParticleList_RemoveCurrent((short *)iVar2);
            }
            iVar1 = (int)ParticleList_Next((ParticleList *)((unsigned short *)iVar2));
        } while (iVar1 != 0);
    }
    return;
}
}
