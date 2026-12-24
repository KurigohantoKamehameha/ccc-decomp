#include "game/vec.h"
#include "game/particle.h"
typedef struct M4 M4;
typedef struct O { char p0[4]; int positionKeys, shapeKeys, directionKeys, rateKeys; char p14[0x38 - 0x14]; Vec3 lastPosition; char positionAnim[8]; char spawnPosition[0xC]; char shapeAnim[8]; Vec3 areaSize; char areaRotation[0xC]; char directionAnim[8]; Vec3 spawnDirection; float spreadAngle, spreadRandom; char rateAnim[8]; float spawnInterval; unsigned short spawnCount; char pA2[0xC4 - 0xA2]; float startTime, endTime, time, lastSpawnTime; signed char flags, flags2; char pD6[2]; short id; short parentEmitter; unsigned char index; char pDD[3]; char particles[8]; } O;

typedef struct Arg { O *emitter; Vec3 origin; Vec3 position; Vec3 velocity; float time; short parent; unsigned char index; } Arg;
void sceVfpuMemset(void *, int, int); O *EmitterPool_GetParent(short); float EffectTime_GetStep(void); M4 *Emitter_BuildRotation(O *, void *); Particle *ParticleList_First(void *); Particle *ParticleList_Next(void *);
void Emitter_GetSpawnBase(O *, Vec3 *, Vec3 *, void *, void *);
void Emitter_GetSpawnOffset(O *, Vec3 *, Particle *, Vec3 *, M4 *); void Vfpu_Vec3Add(Vec3 *, Vec3 *, Vec3 *);
void Emitter_GetSpawnDirection(O *, Vec3 *, void *, Vec3 *, Vec3 *, Vec3 *, float, float); void ParticleList_Spawn(void *, Arg *);
static __inline float Get(Particle *q, unsigned char i) { return q->spawnTimes[i]; }
static __inline void Set(Particle *q, unsigned char i, float v) { q->spawnTimes[i] = v; }
void Emitter_SpawnFromParent(O *o)
{
    O *sa;
    M4 *en;
    Arg arg;
    void *r2;
    float s;
    int zn;
    unsigned ta;
    float d2;
    float step, gap;
    sceVfpuMemset(&arg, 0, sizeof(Arg));
    float ja;
    Particle *q;
    zn = 0;
    sa = EmitterPool_GetParent(o->id);
    r2 = sa->particles;
    arg.emitter = o;
    arg.time = o->time;
    arg.index = o->index;
    step = EffectTime_GetStep();
    gap = o->spawnInterval;
    en = Emitter_BuildRotation(o, o->areaRotation);
    for (q = ParticleList_First(r2); q; q = ParticleList_Next(r2)) {
        float va;
        float c2;
        float last = Get(q, sa->index);
        va = sa->time - step;
        c2 = va - last;
        if (c2 < o->startTime || (!(c2 < o->endTime) && !((unsigned)o->flags & 2))) {
            if (c2 < o->startTime || (o->flags2 & 0x20)) continue;
        }
        if (o->spawnInterval > 0.0f) {
            Vec3 pos;
            float ax;
            Vec3 rel;
            ta = 0;
            float prev = Get(q, o->index);
            s = c2 - o->startTime;
            d2 = prev;
            if (s < step) ta = 1;
            ja = va - d2;
            if (!ta && ja < o->spawnInterval) continue;
            arg.parent = q->node;
            Emitter_GetSpawnBase(o, &pos, &arg.origin, q, o->spawnPosition);
            for (ax = 0.0f; ax < step; ax += gap) {
                if (!(o->flags & 2) && !(o->time + ax < o->endTime) && ax != 0.0f) {
                    if (o->flags2 & 0x20) break;
                }
                for (zn = 0; zn < o->spawnCount; zn = zn + 1) {
                    Emitter_GetSpawnOffset(o, &rel, q, &o->areaSize, en);
                    Vfpu_Vec3Add(&arg.position, &pos, &rel);
                    Emitter_GetSpawnDirection(o, &arg.velocity, q, &o->spawnDirection, &arg.position, &arg.position, o->spreadAngle, o->spreadRandom);
                    if (o->flags & 0x10) {
                        arg.origin.z = 0.0f;
                        arg.position.z = 0.0f;
                        arg.velocity.z = 0.0f;
                    }
                    ParticleList_Spawn(o->particles, &arg);
                }
            }
            Set(q, o->index, va);
        }
        else if (0x40 & q->state) {
            arg.parent = q->node;
            Vec3 pos;
            Emitter_GetSpawnBase(o, &pos, &arg.origin, q, o->spawnPosition);
            Vec3 rel;
            for (zn = 0; o->spawnCount > zn; ++zn) {
                Emitter_GetSpawnOffset(o, &rel, q, &o->areaSize, en);
                Vfpu_Vec3Add(&arg.position, &pos, &rel);
                Emitter_GetSpawnDirection(o, &arg.velocity, q, &o->spawnDirection, &arg.position, &arg.position, o->spreadAngle, o->spreadRandom);
                if (o->flags & 0x10) {
                    arg.origin.z = 0.0f;
                    arg.position.z = 0.0f;
                    arg.velocity.z = 0.0f;
                }
                ParticleList_Spawn(o->particles, &arg);
            }
        }
    }
}
