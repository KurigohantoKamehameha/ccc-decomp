#include "game/vec.h"
#include "game/emitter.h"
#include "game/particle_spawn.h"
#include "game/effect_time_funcs.h"
#include "game/emitter_dir_anim_funcs.h"
#include "game/emitter_funcs.h"
#include "game/emitter_pos_anim_funcs.h"
#include "game/emitter_rate_anim_funcs.h"
#include "game/emitter_shape_anim_funcs.h"
#include "game/particle_list_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" {
typedef struct M4 M4;

void Emitter_SpawnParticles(Emitter *o)
{
    ParticleSpawn p;
    Vec3 pos;
    Vec3 a;
    Vec3 b;
    Vec3 q;
    Vec3 c;
    float dt;
    int first;
    int i;
    float cur;
    if (!o)
        return;
    dt = o->time - o->lastSpawnTime;
    first = o->flags & 1;
    if (first) {
        o->flags &= ~1;
    } else {
        EmitterPosAnim_Update(&o->position, o->positionKeys);
        EmitterShapeAnim_Update(&o->shape, o->shapeKeys);
        EmitterDirAnim_Update(&o->direction, o->directionKeys);
        EmitterRateAnim_Update(&o->rate, o->rateKeys);
    }
    if (o->rate.count == 0)
        return;
    if (!first && dt < o->rate.interval)
        return;
    {
        float step, gap, f0, f1;
        M4 *m;
        sceVfpuMemset((unsigned char *)&p, 0, sizeof(ParticleSpawn));
        step = EffectTime_GetStep();
        m = (M4 *)Emitter_BuildRotation(o, &o->shape.rotation);
        p.emitter = o;
        p.time = o->time;
        p.parent = -1;
        p.index = o->index;
        gap = o->rate.interval * step;
        Emitter_GetSpawnBase(o, &pos, &p.origin, 0, &o->position.position);
        a = o->shape.size;
        b = o->direction.direction;
        f0 = o->direction.spreadAngle;
        f1 = o->direction.spreadRandom;
        for (cur = 0.0f; cur < step; cur += gap) {
            if (!first) {
                if (!(o->flags & 2) && !(o->time + cur < o->endTime))
                    break;
            } else {
                if (!(o->flags & 2) && !(o->time + cur < o->endTime) && cur != 0.0f)
                    break;
            }
            if (first)
                q = pos;
            else
                Vfpu_Vec3Lerp(&q, &o->lastPosition, &pos, 1.0f - cur / step);
            for (i = 0; i < o->rate.count; i++) {
                Emitter_GetSpawnOffset(o, (Mat4A *)&c, 0, &a, (Mat4A *)m);
                Vfpu_Vec3Add(&p.position, &q, &c);
                Emitter_GetSpawnDirection(o, &p.velocity, 0, &b, &p.position, &pos, f0, f1);
                if (o->flags & 0x10) {
                    p.origin.z = 0.0f;
                    p.position.z = 0.0f;
                    p.velocity.z = 0.0f;
                }
                ParticleList_Spawn(&o->particles, &p);
            }
        }
    }
    o->lastPosition = pos;
    o->lastSpawnTime = o->time;
}
}
