#include "game/battle_mem_funcs.h"
#include "game/battle_mem_globals.h"

extern "C" {
int __record_needed_destruction(int *, int *);
extern int g_BattleGlobalsDtorNode;

void BattleMem_StaticInit(void)
{
    *((int *)(((signed char *)(&g_BattleMem)) + 0xC)) =
        (*((int *)(((signed char *)(&g_BattleMem)) + 8)) = (*((int *)(((signed char *)(&g_BattleMem)) + 4)) =
                                                                (*((int *)(((signed char *)(&g_BattleMem)) + 0)) = 0)));
    __record_needed_destruction(&g_BattleGlobalsDtorNode, (int *)&g_BattleMem);
}
}
