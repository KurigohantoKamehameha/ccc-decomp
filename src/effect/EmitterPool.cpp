#include "game/elem_funcs.h"
#include "game/emitter.h"
#include "game/emitter_funcs.h"
#include "game/emitter_pool_funcs.h"
#include "game/emitter_pool_globals.h"

char *EmitterPool_InitList(char *base, int n)
{
    int i;
    char *end;
    base = (char *)(((int)base + 0x1F) & ~0x1F);
    end = base + n * 0xFC;
    g_EmitterPool.items = (struct Emitter *)base;
    g_EmitterPool.capacity = n;
    g_EmitterPool.count = 0;
    g_EmitterPool.last = 0;
    for (i = 0; i < n; i++)
        Emitter_Clear(&g_EmitterPool.items[i]);
    return end;
}

void EmitterPool_FreeEmitter(Emitter *p0)
{
    EmitterPool_FreeIndex(p0->id);
}

typedef struct Item {
    int f[0x3F];
} Item;

void EmitterPool_FreeIndex(int i)
{
    if (i >= 0 && i < g_EmitterPool.capacity) {
        EmitterPool_FreeIndexStub(i);
        g_EmitterPool.last = i;
        Elem_ClearNoFail((Item *)&g_EmitterPool.items[i]);
        if (g_EmitterPool.count > 0)
            g_EmitterPool.count--;
    }
}

int EmitterPool_Init(int a, int b)
{
    return (int)EmitterPool_InitList((char *)a, b);
}

int EmitterPool_New(int a, EmitterEntry *emitterEntry, short c, unsigned char d, int e)
{
    Emitter *emitter = Elem_NewOrFail();
    if (emitter) {
        if (Emitter_Setup(emitter, (char *)a, emitterEntry, c, d, e))
            return emitter->id;
        EmitterPool_FreeEmitter(emitter);
    }
    return -1;
}

void EmitterPool_Free(int p0)
{
    EmitterPool_FreeIndex(((p0 << 16) >> 16));
}

void EmitterPool_FreeIndexStub(short arg0)
{
}

int EmitterPool_Get(int arg0)
{
    int new_var;
    int var_v0;
    var_v0 = 0;
    new_var = ((short)arg0) * 0xFC;
    if ((((short)arg0) >= 0) && (((short)arg0) < (*((int *)(((signed char *)(&g_EmitterPool)) + 4))))) {
        var_v0 = (*((int *)(((signed char *)(&g_EmitterPool)) + 0))) + new_var;
    }
    if (0) {
    }
    return var_v0;
}

int EmitterPool_GetParent(short param_1)
{
    int iVar1;

    iVar1 = EmitterPool_Get((int)param_1);
    if (iVar1 == 0) {
        return 0;
    }
    iVar1 = EmitterPool_Get((int)*(short *)(iVar1 + 0xda));
    return iVar1;
}
