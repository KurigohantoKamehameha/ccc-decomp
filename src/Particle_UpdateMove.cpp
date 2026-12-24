#include "game/vec.h"
#include "game/emitter.h"
#include "game/effect_time_funcs.h"
#include "game/force_keys_funcs.h"
#include "game/key_anim_funcs.h"
#include "game/libc_funcs.h"
#include "game/particle_funcs.h"
#include "game/vfpu_funcs.h"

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

double func_08994908(double, double);

static __inline int Flip(Emitter *p)
{
    return ((unsigned)(p->flags & 0x10)) >> 4;
}

void Particle_UpdateMove(void *o, Emitter *p)
{
    Vec3 v;
    Vec3 d;
    float dt = EffectTime_GetParticleStep();
    int flip = Flip(p);
    if (((O *)o)->flags & 4) {
        ((O *)o)->state &= ~0x40;
        return;
    }
    {
        float s, r, k;
        ((O *)o)->previousPosition = ((O *)o)->pos;
        r = ((O *)o)->forceStrength;
        s = ((O *)o)->speed;
        int c = KeyAnim_IsFlag4((KeyAnim *)(((O *)o)->forceAnim));
        int f = ((O *)o)->state;
        if (!c)
            r = dt * r;
        k = p->gravity;
        if (dt != 1.0f)
            s = dt * s;
        if (f & 0x20)
            v = ((O *)o)->velocity;
        else if (s != 0.0f)
            Vfpu_Vec3Scale(&v, &((O *)o)->velocity, s);
        else
            sceVfpuMemset((unsigned char *)&v, 0, sizeof(Vec3));
        if (r != 0.0f) {
            switch (ForceKeys_GetKind((char *)p->forceKeys)) {
            case 0:
                Particle_GetForceWorld((int)((O *)o), &d, r);
                break;
            case 1:
                Particle_GetForceLocal((Particle *)((O *)o), &d, r);
                break;
            case 2:
                Particle_GetForceRotated((Particle *)((O *)o), &d, r);
                break;
            }
            if (flip)
                d.y = -d.y;
            Vfpu_Vec3Add(&v, &v, &d);
        }
        if (k != 0.0f) {
            float de = EffectTime_GetParticleStep();
            float ca = ((O *)o)->time;
            int fl = ((O *)o)->state;
            float bb = ca + de;
            float y = v.y;
            if (bb != ca)
                ((O *)o)->fallSpeed = func_08994908(((O *)o)->fallSpeed, k * fabs(bb - ca));
            if (!(fl & 0x80))
                v.y = y + ((O *)o)->fallSpeed * dt;
            else
                v.y = y - dt * k;
        }
        if (s != 0.0f || r != 0.0f || k != 0.0f)
            Vfpu_Vec3Add(&((O *)o)->pos, &((O *)o)->pos, &v);
    }
}
}
