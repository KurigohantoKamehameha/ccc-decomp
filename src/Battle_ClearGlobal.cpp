#include "game/battle_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int g_Battle;

void Battle_ClearGlobal(void)
{
    g_Battle = 0;
    Battle_ClearGlobalStub();
}

#ifdef __cplusplus
}
#endif
