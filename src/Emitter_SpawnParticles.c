#include "game/vec.h"

typedef struct M4 M4;
typedef struct S14 { char p[0x14]; } S14;
typedef struct O { char p0[4]; int k4, k8, kC, k10; char p14[0x38 - 0x14]; Vec3 last; char s44[8]; char s4C[0xC]; char s58[8]; Vec3 v60; char s6C[0xC]; char s78[8]; Vec3 v80; float f8C, f90; char s94[8]; float f9C; unsigned short nA0; char pA2[0xC8 - 0xA2]; float fC8, fCC, fD0; signed char d4, d5; char pD6[6]; unsigned char dc; char pDD[3]; char sE0[8]; } O;
typedef struct Arg { O *o; Vec3 a; Vec3 b; Vec3 c; float t; short id; unsigned char dc; } Arg;
void EmitterPosAnim_Update(void *, int); void EmitterDirAnim_Update(void *, int); void EmitterShapeAnim_Update(void *, int); void EmitterRateAnim_Update(void *, int);
void sceVfpuMemset(void *, int, int); float EffectTime_GetStep(void); M4 *Emitter_BuildRotation(O *, void *);
void Emitter_GetSpawnBase(O *, Vec3 *, Vec3 *, void *, void *);
void func_08998858(Vec3 *, Vec3 *, Vec3 *, float); void Emitter_GetSpawnOffset(O *, Vec3 *, void *, Vec3 *, M4 *); void Vfpu_Vec3Add(Vec3 *, Vec3 *, Vec3 *);
void Emitter_GetSpawnDirection(O *, Vec3 *, void *, Vec3 *, Vec3 *, Vec3 *, float, float); void ParticleList_Spawn(void *, Arg *);
void Emitter_SpawnParticles(O *o)
{
    Arg p;
    Vec3 pos;
    Vec3 a;
    Vec3 b;
    Vec3 q;
    Vec3 c;
    float dt;
    int first;
    int i;
    float cur;
    if (!o) return;
    dt = o->fCC - o->fD0;
    first = o->d4 & 1;
    if (first) {
        o->d4 &= ~1;
    } else {
        EmitterPosAnim_Update(o->s44, o->k4);
        EmitterDirAnim_Update(o->s58, o->k8);
        EmitterShapeAnim_Update(o->s78, o->kC);
        EmitterRateAnim_Update(o->s94, o->k10);
    }
    if (o->nA0 == 0) return;
    if (!first && dt < o->f9C) return;
    {
        float step, gap, f0, f1;
        M4 *m;
        sceVfpuMemset(&p, 0, sizeof(Arg));
        step = EffectTime_GetStep();
        m = Emitter_BuildRotation(o, o->s6C);
        p.o = o;
        p.t = o->fCC;
        p.id = -1;
        p.dc = o->dc;
        gap = o->f9C * step;
        Emitter_GetSpawnBase(o, &pos, &p.a, 0, o->s4C);
        a = o->v60;
        b = o->v80;
        f0 = o->f8C;
        f1 = o->f90;
        for (cur = 0.0f; cur < step; cur += gap) {
            if (!first) {
                if (!(o->d4 & 2) && !(o->fCC + cur < o->fC8)) break;
            } else {
                if (!(o->d4 & 2) && !(o->fCC + cur < o->fC8) && cur != 0.0f) break;
            }
            if (first)
            q = pos;
            else
            func_08998858(&q, &o->last, &pos, 1.0f - cur / step);
            for (i = 0; i < o->nA0; i++) {
                Emitter_GetSpawnOffset(o, &c, 0, &a, m);
                Vfpu_Vec3Add(&p.b, &q, &c);
                Emitter_GetSpawnDirection(o, &p.c, 0, &b, &p.b, &pos, f0, f1);
                if (o->d4 & 0x10) {
                    p.a.z = 0.0f;
                    p.b.z = 0.0f;
                    p.c.z = 0.0f;
                }
                ParticleList_Spawn(o->sE0, &p);
            }
        }
    }
    o->last = pos;
    o->fD0 = o->fCC;
}
