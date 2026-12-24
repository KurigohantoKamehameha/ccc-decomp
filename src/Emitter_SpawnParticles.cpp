#include "game/vec.h"
#include "game/emitter.h"
#include "game/particle_spawn.h"

extern "C" {
typedef struct M4 M4;

void EmitterPosAnim_Update(void *, int);
void EmitterShapeAnim_Update(void *, int);
void EmitterDirAnim_Update(void *, int);
void EmitterRateAnim_Update(void *, int);
void sceVfpuMemset(void *, int, int);
float EffectTime_GetStep(void);
M4 *Emitter_BuildRotation(Emitter *, void *);
void Emitter_GetSpawnBase(Emitter *, Vec3 *, Vec3 *, void *, void *);
void Vfpu_Vec3Lerp(Vec3 *, Vec3 *, Vec3 *, float);
void Emitter_GetSpawnOffset(Emitter *, Vec3 *, void *, Vec3 *, M4 *);
void Vfpu_Vec3Add(Vec3 *, Vec3 *, Vec3 *);
void Emitter_GetSpawnDirection(Emitter *, Vec3 *, void *, Vec3 *, Vec3 *, Vec3 *, float, float);
void ParticleList_Spawn(void *, ParticleSpawn *);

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
        sceVfpuMemset(&p, 0, sizeof(ParticleSpawn));
        step = EffectTime_GetStep();
        m = Emitter_BuildRotation(o, &o->shape.rotation);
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
                Emitter_GetSpawnOffset(o, &c, 0, &a, m);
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
