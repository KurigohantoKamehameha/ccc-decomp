#include "game/battle_mem_funcs.h"
#include "game/mem_funcs.h"
#include "game/volatile_mem_funcs.h"

extern "C" {
typedef struct G {
    void *p;
    int f4;
    int f8;
    unsigned int fC;
} G;

extern G g_BattleMem;
extern int g_BattleMemSize, g_BattleMemBase;

void BattleMem_Unlock(void)
{
    if (g_BattleMem.fC & 1) {
        Mem_FreeHeap3(g_BattleMem.p);
        g_BattleMem.p = 0;
        g_BattleMem.fC &= ~1;
    } else {
        g_BattleMem.p = 0;
    }
    g_BattleMem.f4 = 0;
    g_BattleMem.f8 = 0;
    g_BattleMemSize = 0;
    g_BattleMemBase = 0;
    VolatileMem_Unlock();
}
}
