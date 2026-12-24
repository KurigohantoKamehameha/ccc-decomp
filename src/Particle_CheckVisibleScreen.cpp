#include "game/vec.h"
#include "game/particle.h"
#include "game/emitter.h"
#include "game/effect_camera_funcs.h"
#include "game/particle_funcs.h"
#include "game/particle_pool_funcs.h"
#include "game/position_keys_funcs.h"
#include "game/vfpu_funcs.h"

struct ParticleView {
    char p[0x30];
    Vec3 pos;
};

extern "C" int Particle_CheckVisibleScreen(Particle *a, Emitter *b, ParticleView *o)
{
    if (b->flags2 & 1)
        Particle_CheckVisibleStub(a, (unsigned char *)ParticlePool_GetColor(a->node), o->pos.x, o->pos.y, o->pos.z);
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
