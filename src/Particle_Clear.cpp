#include "game/particle_funcs.h"

struct S1;

struct S1 {
    char pad0[0x1A4];
    int model;
    int motionId;
    char pad1AC[0x90];
    short state;
    short node;
    short next;
    short parent;
};

extern "C" int sceVfpuMemset(S1 *, int, int);
extern "C" int Vfpu_Mat4Identity(S1 *);

int Particle_Clear(Particle *particle)
{
    S1 *p0 = (S1 *)particle;
    sceVfpuMemset(p0, 0, 0x250);
    Vfpu_Mat4Identity(p0);
    int r2 = Vfpu_Mat4Identity((S1 *)((char *)p0 + 64));
    p0->model = 0;
    p0->motionId = 0;
    p0->state = 0;
    p0->node = -1;
    p0->next = -1;
    p0->parent = -1;
    return r2;
}
