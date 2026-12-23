#include "game/vec.h"

typedef struct Part { char p0[0x30]; void *k30; char p34[0xA4 - 0x34]; float fA4; char pA8[0xD4 - 0xA8]; signed char d4; } Part;
typedef struct O { char p0[0x9C]; Vec3 pos; Vec3 old; Vec3 vel; char pC0[0x118 - 0xC0]; float f118; char p11C[0x170 - 0x11C]; char s170[0x14]; float f184; char p188[0x1AC - 0x188]; float f1AC; char p1B0[8]; float f1B8; char p1BC[0x23C - 0x1BC]; signed char f23C, f23D; } O;
float EffectTime_GetParticleStep(void); int KeyAnim_IsFlag4(void *); void Vfpu_Vec3Scale(Vec3 *, const Vec3 *, float); void sceVfpuMemset(void *, int, int); unsigned short func_089561B4(void *);
void Particle_GetForceWorld(O *, Vec3 *, float); void Particle_GetForceLocal(O *, Vec3 *, float); void Particle_GetForceRotated(O *, Vec3 *, float); void Vfpu_Vec3Add(Vec3 *, const Vec3 *, const Vec3 *); double fabs(double); double func_08994908(double, double);
static __inline int Flip(Part *p) { return ((unsigned)(p->d4 & 0x10)) >> 4; }
void Particle_UpdateMove(O *o, Part *p)
{
    Vec3 v;
    Vec3 d;
    float dt = EffectTime_GetParticleStep();
    int flip = Flip(p);
    if (o->f23D & 4) { o->f23C &= ~0x40; return; } {
        float s, r, k;
        o->old = o->pos;
        r = o->f184;
        s = o->f118;
        int c = KeyAnim_IsFlag4(o->s170); int f = o->f23C; if (!c) r = dt * r;
        k = p->fA4;
        if (dt != 1.0f) s = dt * s;
        if (f & 0x20)
        v = o->vel;
        else if (s != 0.0f)
        Vfpu_Vec3Scale(&v, &o->vel, s);
        else
        sceVfpuMemset(&v, 0, sizeof(Vec3));
        if (r != 0.0f) {
            switch (func_089561B4(p->k30)) {
                case 0:
                Particle_GetForceWorld(o, &d, r);
                break;
                case 1:
                Particle_GetForceLocal(o, &d, r);
                break;
                case 2:
                Particle_GetForceRotated(o, &d, r);
                break;
            }
            if (flip) d.y = -d.y;
            Vfpu_Vec3Add(&v, &v, &d);
        }
        if (k != 0.0f) {
            float de = EffectTime_GetParticleStep();
            float ca = o->f1AC;
            int fl = o->f23C;
            float bb = ca + de;
            float y = v.y;
            if (bb != ca) o->f1B8 = func_08994908(o->f1B8, k * fabs(bb - ca));
            if (!(fl & 0x80))
            v.y = y + o->f1B8 * dt;
            else
            v.y = y - dt * k;
        }
        if (s != 0.0f || r != 0.0f || k != 0.0f) Vfpu_Vec3Add(&o->pos, &o->pos, &v);
    }
}
