#include "game/vec.h"
#include "game/emitter.h"

extern "C" {
typedef struct O {
    char p0[0x9C];
    Vec3 pos;
    Vec3 previousPosition;
    Vec3 velocity;
    char pC0[0x118 - 0xC0];
    float speed;
    char p11C[0x170 - 0x11C];
    char forceAnim[0x14];
    float forceStrength;
    char p188[0x1AC - 0x188];
    float time;
    char p1B0[8];
    float fallSpeed;
    char p1BC[0x23C - 0x1BC];
    signed char state, flags;
} O;

float EffectTime_GetParticleStep(void);
int KeyAnim_IsFlag4(void *);
void Vfpu_Vec3Scale(Vec3 *, const Vec3 *, float);
void sceVfpuMemset(void *, int, int);
unsigned short ForceKeys_GetKind(void *);
void Particle_GetForceWorld(O *, Vec3 *, float);
void Particle_GetForceLocal(O *, Vec3 *, float);
void Particle_GetForceRotated(O *, Vec3 *, float);
void Vfpu_Vec3Add(Vec3 *, const Vec3 *, const Vec3 *);
double fabs(double);
double func_08994908(double, double);

static __inline int Flip(Emitter *p)
{
    return ((unsigned)(p->flags & 0x10)) >> 4;
}

void Particle_UpdateMove(O *o, Emitter *p)
{
    Vec3 v;
    Vec3 d;
    float dt = EffectTime_GetParticleStep();
    int flip = Flip(p);
    if (o->flags & 4) {
        o->state &= ~0x40;
        return;
    }
    {
        float s, r, k;
        o->previousPosition = o->pos;
        r = o->forceStrength;
        s = o->speed;
        int c = KeyAnim_IsFlag4(o->forceAnim);
        int f = o->state;
        if (!c)
            r = dt * r;
        k = p->gravity;
        if (dt != 1.0f)
            s = dt * s;
        if (f & 0x20)
            v = o->velocity;
        else if (s != 0.0f)
            Vfpu_Vec3Scale(&v, &o->velocity, s);
        else
            sceVfpuMemset(&v, 0, sizeof(Vec3));
        if (r != 0.0f) {
            switch (ForceKeys_GetKind(p->forceKeys)) {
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
            if (flip)
                d.y = -d.y;
            Vfpu_Vec3Add(&v, &v, &d);
        }
        if (k != 0.0f) {
            float de = EffectTime_GetParticleStep();
            float ca = o->time;
            int fl = o->state;
            float bb = ca + de;
            float y = v.y;
            if (bb != ca)
                o->fallSpeed = func_08994908(o->fallSpeed, k * fabs(bb - ca));
            if (!(fl & 0x80))
                v.y = y + o->fallSpeed * dt;
            else
                v.y = y - dt * k;
        }
        if (s != 0.0f || r != 0.0f || k != 0.0f)
            Vfpu_Vec3Add(&o->pos, &o->pos, &v);
    }
}
}
