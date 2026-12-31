#include "game/addr.h"
#include "game/effect_heap_funcs.h"
#include "game/elem_funcs.h"
#include "game/emitter.h"
#include "game/emitter_funcs.h"
#include "game/emitter_pool_globals.h"
#include "game/particle_list_funcs.h"

void Elem_ClearNoFail(Item *item)
{
    Emitter *emitter = (Emitter *)item;
    emitter->positionKeys = 0;
    emitter->shapeKeys = 0;
    emitter->directionKeys = 0;
    emitter->rateKeys = 0;
    emitter->textureKeys = 0;
    emitter->uvKeys = 0;
    emitter->uvKeys2 = 0;
    emitter->scaleKeys = 0;
    emitter->speedKeys = 0;
    emitter->colorKeys = 0;
    emitter->rotationKeys = 0;
    emitter->forceKeys = 0;
    emitter->offsetKeys = 0;
    emitter->flags16 = 0;
    emitter->particleLife = 0;
    emitter->startTime = 0.0f;
    emitter->endTime = 0.0f;
    emitter->time = 0.0f;
    emitter->lastSpawnTime = 0.0f;
    emitter->id = -1;
    emitter->parentEmitter = -1;
    emitter->priority = 0;
    if (emitter->quads != 0) {
        EffectHeap_Free(emitter->quads);
        emitter->quads = 0;
    }
    ParticleList_Free((Addr)&emitter->particles);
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
