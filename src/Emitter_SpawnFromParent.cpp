#include "game/vec.h"
#include "game/particle.h"
#include "game/emitter.h"
#include "game/particle_spawn.h"

extern "C" {
typedef struct M4 M4;

void sceVfpuMemset(void *, int, int);
Emitter *EmitterPool_GetParent(short);
float EffectTime_GetStep(void);
M4 *Emitter_BuildRotation(Emitter *, void *);
Particle *ParticleList_First(void *);
Particle *ParticleList_Next(void *);
void Emitter_GetSpawnBase(Emitter *, Vec3 *, Vec3 *, void *, void *);
void Emitter_GetSpawnOffset(Emitter *, Vec3 *, Particle *, Vec3 *, M4 *);
void Vfpu_Vec3Add(Vec3 *, Vec3 *, Vec3 *);
void Emitter_GetSpawnDirection(Emitter *, Vec3 *, void *, Vec3 *, Vec3 *, Vec3 *, float, float);
void ParticleList_Spawn(void *, ParticleSpawn *);

static __inline float Get(Particle *q, unsigned char i)
{
    return q->spawnTimes[i];
}

static __inline void Set(Particle *q, unsigned char i, float v)
{
    q->spawnTimes[i] = v;
}

void Emitter_SpawnFromParent(Emitter *o)
{
    Emitter *sa;
    M4 *en;
    ParticleSpawn arg;
    void *r2;
    float s;
    int zn;
    unsigned ta;
    float d2;
    float step, gap;
    sceVfpuMemset(&arg, 0, sizeof(ParticleSpawn));
    float ja;
    Particle *q;
    zn = 0;
    sa = EmitterPool_GetParent(o->id);
    r2 = &sa->particles;
    arg.emitter = o;
    arg.time = o->time;
    arg.index = o->index;
    step = EffectTime_GetStep();
    gap = o->rate.interval;
    en = Emitter_BuildRotation(o, &o->shape.rotation);
    for (q = ParticleList_First(r2); q; q = ParticleList_Next(r2)) {
        float va;
        float c2;
        float last = Get(q, sa->index);
        va = sa->time - step;
        c2 = va - last;
        if (c2 < o->startTime || (!(c2 < o->endTime) && !((unsigned)o->flags & 2))) {
            if (c2 < o->startTime || (o->flags2 & 0x20))
                continue;
        }
        if (o->rate.interval > 0.0f) {
            Vec3 pos;
            float ax;
            Vec3 rel;
            ta = 0;
            float prev = Get(q, o->index);
            s = c2 - o->startTime;
            d2 = prev;
            if (s < step)
                ta = 1;
            ja = va - d2;
            if (!ta && ja < o->rate.interval)
                continue;
            arg.parent = q->node;
            Emitter_GetSpawnBase(o, &pos, &arg.origin, q, &o->position.position);
            for (ax = 0.0f; ax < step; ax += gap) {
                if (!(o->flags & 2) && !(o->time + ax < o->endTime) && ax != 0.0f) {
                    if (o->flags2 & 0x20)
                        break;
                }
                for (zn = 0; zn < o->rate.count; zn = zn + 1) {
                    Emitter_GetSpawnOffset(o, &rel, q, &o->shape.size, en);
                    Vfpu_Vec3Add(&arg.position, &pos, &rel);
                    Emitter_GetSpawnDirection(o, &arg.velocity, q, &o->direction.direction, &arg.position,
                        &arg.position, o->direction.spreadAngle, o->direction.spreadRandom);
                    if (o->flags & 0x10) {
                        arg.origin.z = 0.0f;
                        arg.position.z = 0.0f;
                        arg.velocity.z = 0.0f;
                    }
                    ParticleList_Spawn(&o->particles, &arg);
                }
            }
            Set(q, o->index, va);
        } else if (0x40 & q->state) {
            arg.parent = q->node;
            Vec3 pos;
            Emitter_GetSpawnBase(o, &pos, &arg.origin, q, &o->position.position);
            Vec3 rel;
            for (zn = 0; o->rate.count > zn; ++zn) {
                Emitter_GetSpawnOffset(o, &rel, q, &o->shape.size, en);
                Vfpu_Vec3Add(&arg.position, &pos, &rel);
                Emitter_GetSpawnDirection(o, &arg.velocity, q, &o->direction.direction, &arg.position, &arg.position,
                    o->direction.spreadAngle, o->direction.spreadRandom);
                if (o->flags & 0x10) {
                    arg.origin.z = 0.0f;
                    arg.position.z = 0.0f;
                    arg.velocity.z = 0.0f;
                }
                ParticleList_Spawn(&o->particles, &arg);
            }
        }
    }
}
}
