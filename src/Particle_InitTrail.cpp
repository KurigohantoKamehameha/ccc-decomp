#include "game/particle_funcs.h"
#include "game/trail_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" {
void Particle_InitTrail(int param_1, void *arg1)
{
    unsigned int uVar1;
    int new_var;
    unsigned char auStack_20[12];
    new_var = 0x1e;
    *((unsigned char *)(param_1 + 0x23c)) = (*((char *)(param_1 + 0x23c))) | 8;
    if (1) {
        sceVfpuMemcpy((unsigned int *)auStack_20, (const unsigned int *)(param_1 + 0xb4), 0xc);
        uVar1 = (unsigned int)Trail_New(new_var, (const Vec3 *)auStack_20);
        *((int *)(param_1 + 0x1a4)) = uVar1;
        return;
    }
}
}
