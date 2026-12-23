#include "game/vec.h"
#include "game/particle.h"
#include "game/emitter.h"
struct O { char p[0x30]; Vec3 pos; };

extern "C" int ParticlePool_GetColor(short);
extern "C" void func_0894893C(Particle *, int, float, float, float);
extern "C" unsigned short func_089560B4(char *);
extern "C" Vec3 *func_08998788(Vec3 *, float, float, float);
extern "C" Vec3 *EffectCamera_ProjectPoint(Vec3 *, Vec3 *);
extern "C" int Particle_CheckVisibleScreen(Particle *a, Emitter *b, O *o)
{
    if (b->flags2 & 1) func_0894893C(a, ParticlePool_GetColor(a->node), o->pos.x, o->pos.y, o->pos.z);
    if (func_089560B4(((char *)b->positionKeys)) == 0xC) {
        Vec3 r, t;
        float x = o->pos.x, y = o->pos.y, z = o->pos.z;
        func_08998788(&t, x, y, z);
        EffectCamera_ProjectPoint(&r, &t);
        o->pos.x = r.x;
        o->pos.y = r.y;
        o->pos.z = r.z;
    }
    return 1;
}
