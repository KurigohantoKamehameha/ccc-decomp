#include "game/mob_layout.h"

typedef struct Ka { float from; int pad; float to; float t; int pad2; unsigned int flags; int pos; int arg; } Ka;
typedef struct Kb { float from; int pad; float to; float t; unsigned int flags; int pos; int arg; } Kb;
typedef struct Ent { unsigned int flags; char pad[0x30]; Ka a[5]; char pad2[0x14]; Kb b[8]; char pad3[0x1E0 - 0x1C8]; } Ent;
typedef struct D { char pad[0x88]; Ent *ent; } D;

void RenderTask_AnimatePos(MobLayout *o, int i, int j, int t, int arg, int bit)
{
    ((D *)o->fD4)->ent[i].a[j].to = ((D *)o->fD4)->ent[i].a[j].from;
    ((D *)o->fD4)->ent[i].a[j].t = t;
    ((D *)o->fD4)->ent[i].a[j].arg = arg;
    ((D *)o->fD4)->ent[i].a[j].pos = 0;
    ((D *)o->fD4)->ent[i].a[j].flags &= ~0x3F;
    ((D *)o->fD4)->ent[i].a[j].flags |= (1 << bit) | 0x80000000;
    ((D *)o->fD4)->ent[i].flags |= 1;
}
