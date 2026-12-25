#include "game/effect_heap_funcs.h"
#include "game/elem_funcs.h"
#include "game/emitter.h"
#include "game/emitter_funcs.h"
#include "game/emitter_pool_globals.h"
#include "game/particle_list_funcs.h"

struct S1;

struct S1 {
    char pad0[0x4];
    int positionKeys;
    int shapeKeys;
    int directionKeys;
    int rateKeys;
    int textureKeys;
    int uvKeys;
    int uvKeys2;
    int scaleKeys;
    int speedKeys;
    int colorKeys;
    int rotationKeys;
    int forceKeys;
    int offsetKeys;
    char pad38[0x8C];
    float startTime;
    float endTime;
    float time;
    float lastSpawnTime;
    short flags;
    short particleLife;
    short id;
    short parentEmitter;
    char padDC[0x1];
    unsigned char priority;
    char padDE[0xE];
    int quads;
};

void Elem_ClearNoFail(Item *item)
{
    S1 *p0 = (S1 *)item;
    p0->positionKeys = 0;
    p0->shapeKeys = 0;
    p0->directionKeys = 0;
    p0->rateKeys = 0;
    p0->textureKeys = 0;
    p0->uvKeys = 0;
    p0->uvKeys2 = 0;
    p0->scaleKeys = 0;
    p0->speedKeys = 0;
    p0->colorKeys = 0;
    p0->rotationKeys = 0;
    p0->forceKeys = 0;
    p0->offsetKeys = 0;
    p0->flags = 0;
    p0->particleLife = 0;
    p0->startTime = 0.0f;
    p0->endTime = 0.0f;
    p0->time = 0.0f;
    p0->lastSpawnTime = 0.0f;
    p0->id = -1;
    p0->parentEmitter = -1;
    p0->priority = 0;
    if (!(p0->quads == 0)) {
        EffectHeap_Free((void *)p0->quads);
        p0->quads = 0;
    }
    ParticleList_Free((int)((char *)p0 + 224));
}

static inline void SetId(Emitter *emitter, short id)
{
    emitter->id = id;
}

Emitter *Elem_NewOrFail(void)
{
    if (g_EmitterPool.count < g_EmitterPool.capacity) {
        int start = g_EmitterPool.last;
        int i = start;
        for (;;) {
            Emitter *emitter = &g_EmitterPool.items[i];
            if (emitter->id < 0) {
                Emitter_Clear(&g_EmitterPool.items[i]);
                int next = (i + 1) % g_EmitterPool.capacity;
                Emitter *emitter = &g_EmitterPool.items[i];
                SetId(emitter, i);
                g_EmitterPool.count++;
                g_EmitterPool.last = next;
                return emitter;
            }
            i = (i + 1) % g_EmitterPool.capacity;
            if (i == start)
                break;
        }
    }
    return 0;
}
