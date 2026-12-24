#include "game/mob_layout.h"
typedef struct Ka { float from; int pad; float to; float t; int pad2; unsigned int flags; int pos; int arg; } Ka;
typedef struct Kb { float from; int pad; float to; float t; unsigned int flags; int pos; int arg; } Kb;
typedef struct Kd { float cur; float b; float a; float to; float t; unsigned int flags; } Kd;
typedef struct Ent { unsigned int flags; char pad[0x30]; Ka a[3]; Kb c[3]; Kb b[3]; Kd d[3]; char pad3[0x5C]; } Ent;
typedef struct D { char pad[0x88]; Ent *ent; } D;

void RenderTask_StartWave(MobLayout *o, int i, int j, int to, int t, int a, int b, int bit)
{
    ((D *)o->fD4)->ent[i].d[j].to = to;
    ((D *)o->fD4)->ent[i].d[j].t = t / 100.0f;
    ((D *)o->fD4)->ent[i].d[j].a = a;
    ((D *)o->fD4)->ent[i].d[j].b = b;
    ((D *)o->fD4)->ent[i].d[j].flags &= ~0x7;
    ((D *)o->fD4)->ent[i].d[j].flags |= (1 << bit) | 0x80000000;
    ((D *)o->fD4)->ent[i].flags |= 1;
}
