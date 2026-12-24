#include "game/battle_mem_funcs.h"
#include "game/mem_funcs.h"
#include "game/volatile_mem_funcs.h"

extern "C" {
typedef struct Cache
{
    void *data;
    int size;
    int used;
    unsigned int flags;
} Cache;

extern Cache g_BattleMem;
extern void *g_BattleMemBase;
extern int g_BattleMemSize;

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
                g_BattleMem.flags |= 1;
            }
        }
    }

    unsigned char valid = g_BattleMem.data != 0;
    if (!(valid & 0xFF)) {
        goto failure;
    }
    return 1;
}
}
