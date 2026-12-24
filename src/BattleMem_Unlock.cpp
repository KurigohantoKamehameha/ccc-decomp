#include "game/battle_mem_funcs.h"
#include "game/mem_funcs.h"
#include "game/volatile_mem_funcs.h"
#include "game/battle_mem_globals.h"

extern "C" {

void BattleMem_Unlock(void)
{
    if (g_BattleMem.flags & 1) {
        Mem_FreeHeap3(g_BattleMem.data);
        g_BattleMem.data = 0;
        g_BattleMem.flags &= ~1;
    } else {
        g_BattleMem.data = 0;
    }
    g_BattleMem.size = 0;
    g_BattleMem.used = 0;
    g_BattleMemSize = 0;
    g_BattleMemBase = 0;
    VolatileMem_Unlock();
}
}
