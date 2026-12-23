#include "game/funcs.h"
#include "game/protos.h"
typedef struct G { void *p; int f4; int f8; unsigned int fC; } G;
extern G D_08B64E50;
extern int D_08A28474, D_08A28470;
void VolatileMem_Unlock(void);
void BattleMem_Unlock(void)
{
    if (D_08B64E50.fC & 1) { Mem_FreeHeap3(D_08B64E50.p); D_08B64E50.p = 0; D_08B64E50.fC &= ~1; } else { D_08B64E50.p = 0; }
    D_08B64E50.f4 = 0;
    D_08B64E50.f8 = 0;
    D_08A28474 = 0;
    D_08A28470 = 0;
    VolatileMem_Unlock();
}
