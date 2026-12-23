typedef struct Ka { float from; int pad; float to; float t; int pad2; unsigned int flags; int pos; int arg; } Ka;
typedef struct Kb { float from; int pad; float to; float t; unsigned int flags; int pos; int arg; } Kb;
typedef struct Ent { unsigned int flags; char pad[0x30]; Ka a[5]; char pad2[0x14]; Kb b[8]; char pad3[0x1E0 - 0x1C8]; } Ent;
typedef struct D { char pad[0x88]; Ent *ent; } D;
typedef struct O { char pad[0xD4]; D *d; } O;
void RenderTask_AnimatePos(O *o, int i, int j, int t, int arg, int bit)
{
    o->d->ent[i].a[j].to = o->d->ent[i].a[j].from;
    o->d->ent[i].a[j].t = t;
    o->d->ent[i].a[j].arg = arg;
    o->d->ent[i].a[j].pos = 0;
    o->d->ent[i].a[j].flags &= ~0x3F;
    o->d->ent[i].a[j].flags |= (1 << bit) | 0x80000000;
    o->d->ent[i].flags |= 1;
}
