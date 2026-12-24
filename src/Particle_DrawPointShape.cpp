#include "game/particle_funcs.h"
#include "game/particle_pool_funcs.h"
#include "game/psp_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" {
struct U {
    char p[0x30];
    float x, y, z;
};

void Particle_DrawPointShape(int a, int k, unsigned short id)
{
    struct U *u = (U *)ParticlePool_GetMatrixOrNull((short)id);
    switch (k) {
    case 0: {
        void *v = sceGuGetMemory(0xC);
        Vfpu_Vec3Set(v, u->x, u->y, u->z);
        sceGuDrawArray(0, (void *)0x180, 1, 0, v);
    } break;
    case 1: {
        void *v = sceGuGetMemory(0xC);
        Vfpu_Vec3Set(v, u->x, u->y, u->z);
        sceGuDrawArray(0, (void *)0x180, 1, 0, v);
    } break;
    }
}
}
