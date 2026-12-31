#include "game/addr.h"
#include "game/battle_mem_funcs.h"
#include "game/battle_mem_globals.h"
#include "game/mem_funcs.h"
#include "game/volatile_mem_funcs.h"

extern "C" {
int __record_needed_destruction(int *, int *);
extern int g_BattleGlobalsDtorNode;
}

int BattleMem_Lock(void)
{
    if (VolatileMem_IsLocked()) {
        return 1;
    }
    if (!VolatileMem_Lock((unsigned int *)&g_BattleMemBase, (unsigned int *)&g_BattleMemSize)) {
    failure:
        return 0;
    }

    void *data = g_BattleMemBase;
    int size = g_BattleMemSize;
    if (!g_BattleMem.data) {
        if (data) {
            g_BattleMem.data = data;
            g_BattleMem.size = size;
            g_BattleMem.used = 0;
        } else {
            g_BattleMem.data = Mem_NewArray(size);
            if (g_BattleMem.data) {
                g_BattleMem.size = size;
                g_BattleMem.used = 0;
                g_BattleMem.flags |= BATTLE_MEM_OWNED;
            }
        }
    }

    unsigned char valid = g_BattleMem.data != 0;
    if (!(valid & 0xFF)) {
        goto failure;
    }
    return 1;
}

void BattleMem_Unlock(void)
{
    if (g_BattleMem.flags & BATTLE_MEM_OWNED) {
        Mem_FreeHeap3(g_BattleMem.data);
        g_BattleMem.data = 0;
        g_BattleMem.flags &= ~BATTLE_MEM_OWNED;
    } else {
        g_BattleMem.data = 0;
    }
    g_BattleMem.size = 0;
    g_BattleMem.used = 0;
    g_BattleMemSize = 0;
    g_BattleMemBase = 0;
    VolatileMem_Unlock();
}

inline unsigned int BattleMem_Take(BattleMem *pool, unsigned int size)
{
    if (size == 0)
        return 0;
    unsigned int end = pool->used + size;
    if (end >= pool->size)
        return 0;
    unsigned int address = (UAddr)pool->data + pool->used;
    pool->used = end;
    return address;
}

extern "C" unsigned int BattleMem_New(unsigned int size, unsigned int align)
{
    unsigned int want = (align + size - 1) & ~(align - 1);
    if (g_BattleMem.data == 0) {
        unsigned int none = 0;
        return none;
    }
    return BattleMem_Take(&g_BattleMem, want);
}

void BattleMem_Free(void *block)
{
}

void BattleMem_StaticInit(void)
{
    g_BattleMem.data = 0;
    g_BattleMem.size = 0;
    g_BattleMem.used = 0;
    g_BattleMem.flags = 0;
    __record_needed_destruction(&g_BattleGlobalsDtorNode, (int *)&g_BattleMem);
}
