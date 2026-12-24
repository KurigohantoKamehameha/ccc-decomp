#include "game/vec.h"
#include "game/particle.h"
#include "game/emitter.h"

struct O {
    char p[0x30];
    Vec3 pos;
};

extern "C" int ParticlePool_GetColor(short);
extern "C" void Particle_CheckVisibleStub(Particle *, int, float, float, float);
extern "C" unsigned short PositionKeys_GetAttachKind(char *);
extern "C" Vec3 *Vfpu_Vec3Set(Vec3 *, float, float, float);
extern "C" Vec3 *EffectCamera_ProjectPoint(Vec3 *, Vec3 *);

extern "C" int Particle_CheckVisibleScreen(Particle *a, Emitter *b, O *o)
{
    if (b->flags2 & 1)
        Particle_CheckVisibleStub(a, ParticlePool_GetColor(a->node), o->pos.x, o->pos.y, o->pos.z);
    if (PositionKeys_GetAttachKind(((char *)b->positionKeys)) == 0xC) {
        Vec3 r, t;
        float x = o->pos.x, y = o->pos.y, z = o->pos.z;
        Vfpu_Vec3Set(&t, x, y, z);
        EffectCamera_ProjectPoint(&r, &t);
        o->pos.x = r.x;
        o->pos.y = r.y;
        o->pos.z = r.z;
    }
    return 1;
}
