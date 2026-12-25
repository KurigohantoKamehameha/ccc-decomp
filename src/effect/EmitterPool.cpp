#include "game/elem_funcs.h"
#include "game/emitter.h"
#include "game/emitter_funcs.h"
#include "game/emitter_pool_funcs.h"
#include "game/emitter_pool_globals.h"

char *EmitterPool_InitList(char *base, int capacity)
{
    int i;
    char *end;
    base = (char *)(((int)base + 0x1F) & ~0x1F);
    end = base + capacity * 0xFC;
    g_EmitterPool.items = (struct Emitter *)base;
    g_EmitterPool.capacity = capacity;
    g_EmitterPool.count = 0;
    g_EmitterPool.last = 0;
    for (i = 0; i < capacity; i++)
        Emitter_Clear(&g_EmitterPool.items[i]);
    return end;
}

void EmitterPool_FreeEmitter(Emitter *emitter)
{
    EmitterPool_FreeIndex(emitter->id);
}

typedef struct Item {
    int f[0x3F];
} Item;

void EmitterPool_FreeIndex(int index)
{
    if (index >= 0 && index < g_EmitterPool.capacity) {
        EmitterPool_FreeIndexStub(index);
        g_EmitterPool.last = index;
        Elem_ClearNoFail((Item *)&g_EmitterPool.items[index]);
        if (g_EmitterPool.count > 0)
            g_EmitterPool.count--;
    }
}

int EmitterPool_Init(int base, int capacity)
{
    return (int)EmitterPool_InitList((char *)base, capacity);
}

int EmitterPool_New(int base, EmitterEntry *emitterEntry, short parentEmitter, unsigned char index, int flag)
{
    Emitter *emitter = Elem_NewOrFail();
    if (emitter) {
        if (Emitter_Setup(emitter, (char *)base, emitterEntry, parentEmitter, index, flag))
            return emitter->id;
        EmitterPool_FreeEmitter(emitter);
    }
    return -1;
}

void EmitterPool_Free(int index)
{
    EmitterPool_FreeIndex(((index << 16) >> 16));
}

void EmitterPool_FreeIndexStub(short arg0)
{
}

int EmitterPool_Get(int index)
{
    int offset;
    int result;
    result = 0;
    offset = ((short)index) * 0xFC;
    if ((((short)index) >= 0) && (((short)index) < (*((int *)(((signed char *)(&g_EmitterPool)) + 4))))) {
        result = (*((int *)(((signed char *)(&g_EmitterPool)) + 0))) + offset;
    }
    if (0) {
    }
    return result;
}

int EmitterPool_GetParent(short index)
{
    int emitter;

    emitter = EmitterPool_Get((int)index);
    if (emitter == 0) {
        return 0;
    }
    emitter = EmitterPool_Get((int)*(short *)(emitter + 0xda));
    return emitter;
}
