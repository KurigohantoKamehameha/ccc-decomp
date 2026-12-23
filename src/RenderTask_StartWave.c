typedef struct Ka { float from; int pad; float to; float t; int pad2; unsigned int flags; int pos; int arg; } Ka;
typedef struct Kb { float from; int pad; float to; float t; unsigned int flags; int pos; int arg; } Kb;
typedef struct Kd { float cur; float b; float a; float to; float t; unsigned int flags; } Kd;
typedef struct Ent { unsigned int flags; char pad[0x30]; Ka a[3]; Kb c[3]; Kb b[3]; Kd d[3]; char pad3[0x1E0 - 0x184]; } Ent;
typedef struct D { char pad[0x88]; Ent *ent; } D;
typedef struct O { char pad[0xD4]; D *d; } O;
void RenderTask_StartWave(O *o, int i, int j, int to, int t, int a, int b, int bit)
{
    o->d->ent[i].d[j].to = to;
    o->d->ent[i].d[j].t = t / 100.0f;
    o->d->ent[i].d[j].a = a;
    o->d->ent[i].d[j].b = b;
    o->d->ent[i].d[j].flags &= ~0x7;
    o->d->ent[i].d[j].flags |= (1 << bit) | 0x80000000;
    o->d->ent[i].flags |= 1;
}
