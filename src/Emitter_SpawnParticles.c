#include "game/vec.h"

typedef struct M4 M4;
typedef struct O { char p0[4]; int positionKeys, shapeKeys, directionKeys, rateKeys; char p14[0x38 - 0x14]; Vec3 lastPosition; char positionAnim[8]; char spawnPosition[0xC]; char shapeAnim[8]; Vec3 areaSize; char areaRotation[0xC]; char directionAnim[8]; Vec3 spawnDirection; float spreadAngle, spreadRandom; char rateAnim[8]; float spawnInterval; unsigned short spawnCount; char pA2[0xC8 - 0xA2]; float endTime, time, lastSpawnTime; signed char flags, flags2; char pD6[6]; unsigned char index; char pDD[3]; char particles[8]; } O;
typedef struct Arg { O *emitter; Vec3 origin; Vec3 position; Vec3 velocity; float time; short parent; unsigned char index; } Arg;
void EmitterPosAnim_Update(void *, int); void EmitterShapeAnim_Update(void *, int); void EmitterDirAnim_Update(void *, int); void EmitterRateAnim_Update(void *, int);
void sceVfpuMemset(void *, int, int); float EffectTime_GetStep(void); M4 *Emitter_BuildRotation(O *, void *);
void Emitter_GetSpawnBase(O *, Vec3 *, Vec3 *, void *, void *);
void func_08998858(Vec3 *, Vec3 *, Vec3 *, float); void Emitter_GetSpawnOffset(O *, Vec3 *, void *, Vec3 *, M4 *); void Vfpu_Vec3Add(Vec3 *, Vec3 *, Vec3 *);
void Emitter_GetSpawnDirection(O *, Vec3 *, void *, Vec3 *, Vec3 *, Vec3 *, float, float); void ParticleList_Spawn(void *, Arg *);
void Emitter_SpawnParticles(O *o)
{
    Arg p;
    Vec3 pos;
    Vec3 a;
    Vec3 b;
    Vec3 q;
    Vec3 c;
    float dt;
    int first;
    int i;
    float cur;
    if (!o) return;
    dt = o->time - o->lastSpawnTime;
    first = o->flags & 1;
    if (first) {
        o->flags &= ~1;
    } else {
        EmitterPosAnim_Update(o->positionAnim, o->positionKeys);
        EmitterShapeAnim_Update(o->shapeAnim, o->shapeKeys);
        EmitterDirAnim_Update(o->directionAnim, o->directionKeys);
        EmitterRateAnim_Update(o->rateAnim, o->rateKeys);
    }
    if (o->spawnCount == 0) return;
    if (!first && dt < o->spawnInterval) return;
    {
        float step, gap, f0, f1;
        M4 *m;
        sceVfpuMemset(&p, 0, sizeof(Arg));
        step = EffectTime_GetStep();
        m = Emitter_BuildRotation(o, o->areaRotation);
        p.emitter = o;
        p.time = o->time;
        p.parent = -1;
        p.index = o->index;
        gap = o->spawnInterval * step;
        Emitter_GetSpawnBase(o, &pos, &p.origin, 0, o->spawnPosition);
        a = o->areaSize;
        b = o->spawnDirection;
        f0 = o->spreadAngle;
        f1 = o->spreadRandom;
        for (cur = 0.0f; cur < step; cur += gap) {
            if (!first) {
                if (!(o->flags & 2) && !(o->time + cur < o->endTime)) break;
            } else {
                if (!(o->flags & 2) && !(o->time + cur < o->endTime) && cur != 0.0f) break;
            }
            if (first)
            q = pos;
            else
            func_08998858(&q, &o->lastPosition, &pos, 1.0f - cur / step);
            for (i = 0; i < o->spawnCount; i++) {
                Emitter_GetSpawnOffset(o, &c, 0, &a, m);
                Vfpu_Vec3Add(&p.position, &q, &c);
                Emitter_GetSpawnDirection(o, &p.velocity, 0, &b, &p.position, &pos, f0, f1);
                if (o->flags & 0x10) {
                    p.origin.z = 0.0f;
                    p.position.z = 0.0f;
                    p.velocity.z = 0.0f;
                }
                ParticleList_Spawn(o->particles, &p);
            }
        }
    }
    o->lastPosition = pos;
    o->lastSpawnTime = o->time;
}
